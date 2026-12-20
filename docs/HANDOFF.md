# HANDOFF

Yeni girdiler **en üste** eklenir. Her oturum sonunda güncelleyin.

---

## 2026-12-20 (ikinci oturum) — Hesap A

**Yapılan:**
- `engine/core` matematik kütüphanesi: `ge/core/Vec.h` (Vec2/3/4), `Quat.h`, `Mat4.h`, tek include: `ge/core/Math.h`. 14 yeni birim testi (toplam 17), `-Werror` ile uyarısız, hepsi geçiyor.
- Launcher: `Baslat.bat` -> `tools/launcher/Launcher.ps1` (PowerShell WinForms). Sol üstte "Güncellemeleri Kontrol Et", otomatik `git pull --ff-only` + `cmake` derleme, sandbox başlatma.
- CI: Linux'ta GLFW Wayland'siz (X11) derlenir (ek paket gerekmesin diye).
- `CLAUDE.md`: B katılana kadar A'nın doğrudan `main`'e push edebilmesi için geçici istisna eklendi.

**Matematik konvansiyonları (renderer ve ECS için önemli):**
- `Mat4` sütun-öncelikli: eleman(satır r, sütun c) = `m[c*4+r]`. Sütun vektör: `v' = M * v`. `A * B` önce B'yi, sonra A'yı uygular.
- Sağ el sistemi, kamera -Z'ye bakar, +Y yukarı.
- `perspective()` / `orthographic()` Vulkan clip uzayı için: derinlik [0,1], **Y zaten çevrilmiş** (ayrıca `proj[1][1] *= -1` yapma).
- `Quat` (x,y,z,w); `a * b` önce b, sonra a rotasyonu.

**Doğrulama durumu:**
- Matematik + testler Linux'ta (GCC 13, `-Werror`) derlendi ve çalıştırıldı: 17/17 geçti.
- `Launcher.ps1` **henüz Windows'ta çalıştırılarak denenmedi** (geliştirme ortamında PowerShell yok); yalnızca kod incelemesi yapıldı. İlk çalıştırmada hata çıkarsa buraya yazın.
- `Window.cpp` / sandbox: kullanıcı Windows'ta derleyip çalıştırdı, çalışıyor (FPS logu görüldü).

**Sıradakiler:**
- `engine/renderer`: Vulkan instance / device / swapchain (Vulkan SDK gerekir; geliştirme ortamında yok, kullanıcının makinesinde doğrulanacak).
- Bellek allocator'ları (arena, pool).
- ECS (Hesap B).

**Bilinen hatalar:** yok.

---
## 2026-12-20 — Hesap A (yigido213 / Claude A)

**Yapılan:**
- Proje iskeleti kuruldu: CMake (C++20), `engine/core` (Types, Log, Time), `engine/platform` (GLFW ile Window), `samples/sandbox` (pencere + ana döngü + FPS logu), `tests` (bağımlılıksız mini test altyapısı).
- `CLAUDE.md` 5. bölümü teknoloji yığınıyla dolduruldu (C++20 + CMake + Vulkan).
- `.clang-format`, `.gitignore`, `.gitattributes` (Git LFS), CI iş akışı eklendi.

**Doğrulama durumu:** `ge_core` + testler derlendi, `ctest` geçti (3 test, uyarısız). `Window.cpp` ve `sandbox` yalnızca sözdizimi olarak derlendi (`-fsyntax-only`); GLFW ile tam link + pencerenin gerçekten açılması **henüz denenmedi** (geliştirme ortamında X11 dev paketleri yoktu). İlk iş: kendi makinenizde `cmake -S . -B build -G Ninja && cmake --build build && ./build/samples/sandbox/sandbox`.

**Branch / PR:** `main` (ilk commit)

**Yarım kalanlar / sıradakiler:**
- `engine/renderer`: Vulkan instance, device, swapchain (Vulkan SDK gerekir).
- `engine/core`: matematik kütüphanesi (vec/mat/quat), bellek allocator'ları.
- `engine/ecs`: ECS tasarımı (Hesap B).
- Test altyapısını Catch2/doctest'e geçirme kararı (DECISIONS.md'ye yazılmalı).

**Diğer taraf için notlar:**
- Public header'lar `engine/<modül>/include/ge/<modül>/` altında, namespace `ge`.
- Yeni modül eklerken `engine/CMakeLists.txt`'ye `add_subdirectory` ekleyin ve `ge_set_warnings(<hedef>)` çağırın.

**Bilinen hatalar:** yok.
