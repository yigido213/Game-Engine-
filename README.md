# Game-Engine-

C++20 + CMake + Vulkan ile geliştirilen gelişmiş oyun motoru.
İki geliştirici, iki Claude hesabı. Çalışma kuralları için [CLAUDE.md](CLAUDE.md) dosyasına bakın.

## Gereksinimler

- CMake >= 3.24
- C++20 destekli derleyici (GCC 13+, Clang 16+, MSVC 2022)
- Ninja (önerilir)
- Vulkan SDK (renderer modülü için; şimdilik opsiyonel)
- Linux için pencere paketleri: `sudo apt install xorg-dev libwayland-dev libxkbcommon-dev`

## Launcher (otomatik güncelleme) — Windows

`Baslat.bat` dosyasına çift tıkla. Açılan pencerede **sol üstte**:

- **Güncellemeleri Kontrol Et** (F5): GitHub'daki `main` ile karşılaştırır, yeni commit'leri listeler.
- **Güncelle ve Derle**: yeni commit'leri çeker (`git pull --ff-only`) ve `cmake` ile derler.
- **Sandbox'ı Çalıştır**: derlenmiş sandbox'ı açar.
- **Otomatik Güncelleme** (işaretli): her 2 dakikada kendiliğinden kontrol eder; yeni commit varsa çekip derler.

Güvenlik: commit'lenmemiş yerel değişikliğin varsa veya sandbox açıksa güncelleme yapılmaz (log'da yazar).
Ayarlar `.launcher.json` dosyasında tutulur (git'e girmez).

## Derleme

```bash
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
./build/samples/sandbox/sandbox
```

Pencere kütüphaneleri olmayan (headless) ortamda yalnızca çekirdek + testler:
`cmake -S . -B build -G Ninja -DGE_BUILD_PLATFORM=OFF`

Windows (Visual Studio):

```powershell
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

## Yapı

| Klasör | İçerik |
|--------|--------|
| `engine/core` | Tipler, log, assert, zamanlayıcı, hash, matematik (Vec2/3/4, Quat, Mat4), bellek (LinearAllocator, ObjectPool), olaylar (Signal) |
| `engine/input` | Klavye/fare durumu (GLFW'den bağımsız, test edilebilir) |
| `engine/platform` | Pencere (GLFW), olayları `engine/input`'a besler |
| `engine/renderer` | Vulkan renderer (henüz yok) |
| `samples/sandbox` | Motoru deneme uygulaması |
| `tests` | Birim testleri |
| `docs` | Mimari notlar, `HANDOFF.md`, `DECISIONS.md` |

## Durum

Aşama 0: iskelet, pencere + ana döngü, log, assert, zamanlayıcı, matematik, bellek ayırıcılar, olaylar, input, test altyapısı (28 test), launcher.
Sıradaki: Vulkan renderer (Vulkan SDK gerekir).
