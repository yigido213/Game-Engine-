#requires -Version 5.1
<#
  Game-Engine- Launcher

  - Sol ustteki "Güncellemeleri Kontrol Et" GitHub'daki main ile karsilastirir.
  - "Otomatik Güncelleme" aciksa yeni commit'leri ceker (git pull --ff-only) ve derler (cmake).
  - Her N dakikada (varsayilan 2) kendiliginden kontrol eder.
  - Commit'lenmemis yerel degisikligin varsa seni korumak icin guncellemez.
  - Sandbox acikken derleme yapmaz (exe kilitli olur); kapatinca tekrar dener.
#>

$ErrorActionPreference = 'Continue'
Add-Type -AssemblyName System.Windows.Forms
Add-Type -AssemblyName System.Drawing
[System.Windows.Forms.Application]::EnableVisualStyles()

$script:Repo         = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$script:Branch       = 'main'
$script:SettingsPath = Join-Path $script:Repo '.launcher.json'
$script:BuiltMarker  = Join-Path $script:Repo 'build\.launcher-built'
$script:Settings     = @{ autoUpdate = $true; checkMinutes = 2 }
$script:Busy         = $false
$script:Sandbox      = $null
$script:LastNotified = ''
$script:WaitNoted    = $false

# ---------------------------------------------------------------- ayarlar
if (Test-Path $script:SettingsPath) {
    try {
        $saved = Get-Content $script:SettingsPath -Raw | ConvertFrom-Json
        if ($null -ne $saved.autoUpdate) { $script:Settings.autoUpdate = [bool]$saved.autoUpdate }
        if ($null -ne $saved.checkMinutes -and [int]$saved.checkMinutes -ge 1) {
            $script:Settings.checkMinutes = [int]$saved.checkMinutes
        }
    } catch { }
}

function Save-Settings {
    try { ($script:Settings | ConvertTo-Json) | Set-Content -Path $script:SettingsPath -Encoding UTF8 } catch { }
}

# ---------------------------------------------------------------- on kontroller
function Show-Fatal([string]$Message) {
    [void][System.Windows.Forms.MessageBox]::Show($Message, 'Game Engine Launcher', 'OK', 'Error')
}

if (-not (Get-Command git -ErrorAction SilentlyContinue)) {
    Show-Fatal 'git bulunamadi. Git for Windows kur: https://git-scm.com/download/win'; exit 1
}
if (-not (Get-Command cmake -ErrorAction SilentlyContinue)) {
    Show-Fatal 'cmake bulunamadi. CMake kur (PATH''e eklemeyi sec): https://cmake.org/download'; exit 1
}
if (-not (Test-Path (Join-Path $script:Repo '.git'))) {
    Show-Fatal "Bu klasor bir git reposu degil: $($script:Repo)"; exit 1
}

# ---------------------------------------------------------------- arayuz
$script:LogBox = New-Object System.Windows.Forms.TextBox
$script:LogBox.Multiline   = $true
$script:LogBox.ReadOnly    = $true
$script:LogBox.ScrollBars  = 'Vertical'
$script:LogBox.Dock        = 'Fill'
$script:LogBox.Font        = New-Object System.Drawing.Font('Consolas', 9)
$script:LogBox.BackColor   = [System.Drawing.Color]::FromArgb(30, 30, 30)
$script:LogBox.ForeColor   = [System.Drawing.Color]::FromArgb(220, 220, 220)

$status = New-Object System.Windows.Forms.StatusStrip
$script:StatusLabel = New-Object System.Windows.Forms.ToolStripStatusLabel
$script:StatusLabel.Spring    = $true
$script:StatusLabel.TextAlign = 'MiddleLeft'
$script:StatusLabel.Text      = 'Hazir'
$script:VerLabel = New-Object System.Windows.Forms.ToolStripStatusLabel
[void]$status.Items.Add($script:StatusLabel)
[void]$status.Items.Add($script:VerLabel)

$menu = New-Object System.Windows.Forms.MenuStrip
$miCheck  = New-Object System.Windows.Forms.ToolStripMenuItem('Güncellemeleri Kontrol Et')
$miUpdate = New-Object System.Windows.Forms.ToolStripMenuItem('Güncelle ve Derle')
$miRun    = New-Object System.Windows.Forms.ToolStripMenuItem('Sandbox''ı Çalıştır')
$miAuto   = New-Object System.Windows.Forms.ToolStripMenuItem('Otomatik Güncelleme')
$miAuto.CheckOnClick = $true
$miAuto.Checked      = [bool]$script:Settings.autoUpdate
$miCheck.ShortcutKeys = [System.Windows.Forms.Keys]::F5
[void]$menu.Items.Add($miCheck)
[void]$menu.Items.Add($miUpdate)
[void]$menu.Items.Add($miRun)
[void]$menu.Items.Add($miAuto)

$form = New-Object System.Windows.Forms.Form
$form.Text          = 'Game Engine Launcher'
$form.Size          = New-Object System.Drawing.Size(900, 560)
$form.StartPosition = 'CenterScreen'
$form.MainMenuStrip = $menu
# Dock sirasi: once Fill, sonra Bottom, en son Top (menu).
$form.Controls.Add($script:LogBox)
$form.Controls.Add($status)
$form.Controls.Add($menu)

# ---------------------------------------------------------------- yardimcilar
function Write-Log([string]$Text) {
    if ([string]::IsNullOrEmpty($Text)) { return }
    $script:LogBox.AppendText($Text.TrimEnd([char[]]"`r`n") + "`r`n")
    [System.Windows.Forms.Application]::DoEvents()
}

function Set-Status([string]$Text) {
    $script:StatusLabel.Text = $Text
    [System.Windows.Forms.Application]::DoEvents()
}

# git'ten kisa, sessiz sorgu (UI'yi dondurmayacak kadar hizli komutlar icin)
function GitQ { & git -C $script:Repo @args 2>$null }

function Set-Version {
    $v = GitQ rev-parse --short HEAD | Select-Object -First 1
    $script:VerLabel.Text = "Sürüm: $v"
}

function Read-Delta([string]$Path, [ref]$Pos) {
    if (-not (Test-Path $Path)) { return '' }
    $fs = [System.IO.File]::Open($Path, 'Open', 'Read', 'ReadWrite')
    try {
        [void]$fs.Seek($Pos.Value, 'Begin')
        $sr = New-Object System.IO.StreamReader($fs)
        $t  = $sr.ReadToEnd()
        $Pos.Value = $fs.Position
        return $t
    } finally { $fs.Dispose() }
}

# Bir programi arka planda calistirir, ciktisini canli olarak log'a yazar, cikis kodunu dondurur.
function Invoke-Step([string]$File, [string]$Arguments, [bool]$Quiet) {
    $outFile = [System.IO.Path]::GetTempFileName()
    $errFile = [System.IO.Path]::GetTempFileName()
    if (-not $Quiet) { Write-Log "> $File $Arguments" }
    $proc = Start-Process -FilePath $File -ArgumentList $Arguments -WorkingDirectory $script:Repo `
        -WindowStyle Hidden -RedirectStandardOutput $outFile -RedirectStandardError $errFile -PassThru
    $null   = $proc.Handle   # cikis kodunun okunabilmesi icin handle'i tut
    $posOut = 0
    $posErr = 0
    while (-not $proc.HasExited) {
        if (-not $Quiet) {
            Write-Log (Read-Delta $outFile ([ref]$posOut))
            Write-Log (Read-Delta $errFile ([ref]$posErr))
        }
        [System.Windows.Forms.Application]::DoEvents()
        Start-Sleep -Milliseconds 100
    }
    $proc.WaitForExit()
    $code = $proc.ExitCode
    if ((-not $Quiet) -or ($code -ne 0)) {
        Write-Log (Read-Delta $outFile ([ref]$posOut))
        Write-Log (Read-Delta $errFile ([ref]$posErr))
    }
    Remove-Item $outFile, $errFile -ErrorAction SilentlyContinue
    return $code
}

function Invoke-Exclusive([scriptblock]$Block) {
    if ($script:Busy) { Write-Log 'Baska bir islem suruyor, bitince tekrar dene.'; return }
    $script:Busy = $true
    try { & $Block }
    catch { Write-Log "HATA: $_"; Set-Status 'Hata olustu' }
    finally { $script:Busy = $false }
}

function Get-SandboxExe {
    foreach ($rel in @('build\samples\sandbox\Debug\sandbox.exe', 'build\samples\sandbox\sandbox.exe')) {
        $p = Join-Path $script:Repo $rel
        if (Test-Path $p) { return $p }
    }
    return $null
}

function Test-NeedsBuild {
    if (-not (Get-SandboxExe)) { return $true }
    if (-not (Test-Path $script:BuiltMarker)) { return $true }
    $built = (Get-Content $script:BuiltMarker -Raw).Trim()
    $head  = (GitQ rev-parse HEAD | Select-Object -First 1)
    return ($built -ne $head)
}

# ---------------------------------------------------------------- is akisi
function Build-Project {
    Set-Status 'Derleniyor...'
    $c = Invoke-Step 'cmake' '-S . -B build' $false
    if ($c -ne 0) { Write-Log 'cmake yapilandirma BASARISIZ.'; Set-Status 'Derleme HATASI'; return $false }
    $c = Invoke-Step 'cmake' '--build build --config Debug' $false
    if ($c -ne 0) { Write-Log 'Derleme BASARISIZ.'; Set-Status 'Derleme HATASI'; return $false }
    $head = (GitQ rev-parse HEAD | Select-Object -First 1)
    try { Set-Content -Path $script:BuiltMarker -Value $head } catch { }
    Write-Log 'Derleme tamam.'
    Set-Status 'Güncel ve derlendi'
    return $true
}

# Geri donus: kac commit geride (>=0), kontrol basarisizsa -1
function Check-Updates([bool]$Quiet) {
    $code = Invoke-Step 'git' "fetch origin $($script:Branch)" $Quiet
    if ($code -ne 0) {
        if (-not $Quiet) { Write-Log 'GitHub''a ulasilamadi (internet / erisim?).' }
        Set-Status 'Kontrol basarisiz'
        return -1
    }
    $behind = [int](GitQ rev-list --count "HEAD..origin/$($script:Branch)")
    $remote = (GitQ rev-parse "origin/$($script:Branch)" | Select-Object -First 1)
    if ($behind -gt 0) {
        if ((-not $Quiet) -or ($remote -ne $script:LastNotified)) {
            Write-Log ("{0} yeni güncelleme var:" -f $behind)
            foreach ($line in (GitQ log --oneline "HEAD..origin/$($script:Branch)")) { Write-Log "  $line" }
            $script:LastNotified = $remote
        }
        Set-Status ("{0} yeni güncelleme var" -f $behind)
    } else {
        if (-not $Quiet) { Write-Log 'Güncel.' }
        Set-Status 'Güncel'
    }
    Set-Version
    return $behind
}

function Do-Update {
    if ($script:Sandbox -and -not $script:Sandbox.HasExited) {
        if (-not $script:WaitNoted) {
            Write-Log 'Sandbox açık. Güncellemek/derlemek için önce kapat (exe kilitli kalır).'
            $script:WaitNoted = $true
        }
        Set-Status 'Sandbox açık, güncelleme bekliyor'
        return
    }
    $script:WaitNoted = $false
    $behind = Check-Updates $false
    if ($behind -lt 0) { return }
    if ($behind -gt 0) {
        $dirty = (GitQ status --porcelain | Out-String).Trim()
        if ($dirty) {
            Write-Log 'Yerel değişikliklerin var; üstüne yazmamak için güncelleme yapılmadı. Önce commit et veya stash yap.'
            Set-Status 'Yerel değişiklik var, güncellenmedi'
            return
        }
        Set-Status 'Güncelleme çekiliyor...'
        $code = Invoke-Step 'git' "pull --ff-only origin $($script:Branch)" $false
        if ($code -ne 0) {
            Write-Log 'git pull başarısız (yerel commit''lerin ayrışmış olabilir).'
            Set-Status 'Güncelleme başarısız'
            return
        }
        Set-Version
    }
    if (Test-NeedsBuild) { [void](Build-Project) }
    else { Write-Log 'Zaten güncel ve derlenmiş.'; Set-Status 'Güncel ve derlendi' }
}

function Start-Sandbox {
    if ($script:Sandbox -and -not $script:Sandbox.HasExited) { Write-Log 'Sandbox zaten çalışıyor.'; return }
    $exe = Get-SandboxExe
    if (-not $exe) { Write-Log 'Sandbox derlenmemiş. "Güncelle ve Derle"yi kullan.'; return }
    $script:Sandbox = Start-Process -FilePath $exe -WorkingDirectory $script:Repo -PassThru
    Write-Log 'Sandbox başlatıldı.'
}

# ---------------------------------------------------------------- olaylar
$miCheck.Add_Click({  Invoke-Exclusive { [void](Check-Updates $false) } })
$miUpdate.Add_Click({ Invoke-Exclusive { Do-Update } })
$miRun.Add_Click({    Start-Sandbox })
$miAuto.Add_CheckedChanged({
    $script:Settings.autoUpdate = [bool]$miAuto.Checked
    Save-Settings
    if ($miAuto.Checked) { Write-Log 'Otomatik güncelleme AÇIK.' } else { Write-Log 'Otomatik güncelleme KAPALI.' }
})

$timer = New-Object System.Windows.Forms.Timer
$timer.Interval = [int]$script:Settings.checkMinutes * 60 * 1000
$timer.Add_Tick({
    if ($script:Busy) { return }
    Invoke-Exclusive {
        $behind = Check-Updates $true
        if (($behind -gt 0) -and $script:Settings.autoUpdate) {
            $sandboxOpen = $script:Sandbox -and -not $script:Sandbox.HasExited
            if (-not $sandboxOpen) { Write-Log 'Otomatik güncelleme başlıyor...' }
            Do-Update
        }
    }
})

$form.Add_Shown({
    Invoke-Exclusive {
        Write-Log "Repo: $($script:Repo)"
        Set-Version
        $behind = Check-Updates $false
        if (($behind -gt 0) -and $script:Settings.autoUpdate) { Do-Update }
        elseif (($behind -ge 0) -and (Test-NeedsBuild)) { Write-Log 'Derleme gerekli.'; [void](Build-Project) }
    }
    $timer.Start()
})

$form.Add_FormClosing({ $timer.Stop(); Save-Settings })

try {
    [void]$form.ShowDialog()
} catch {
    Show-Fatal "Launcher hatası: $_"
}
