# Game-Engine-

C++20 + CMake + Vulkan ile geliştirilen gelişmiş oyun motoru.
İki geliştirici, iki Claude hesabı. Çalışma kuralları için [CLAUDE.md](CLAUDE.md) dosyasına bakın.

## Gereksinimler

- CMake >= 3.24
- C++20 destekli derleyici (GCC 13+, Clang 16+, MSVC 2022)
- Ninja (önerilir)
- Vulkan SDK (renderer modülü için; şimdilik opsiyonel)
- Linux için pencere paketleri: `sudo apt install xorg-dev libwayland-dev libxkbcommon-dev`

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
| `engine/core` | Tipler, log, zamanlayıcı (ileride bellek, matematik) |
| `engine/platform` | Pencere, girdi (GLFW) |
| `engine/renderer` | Vulkan renderer (henüz yok) |
| `samples/sandbox` | Motoru deneme uygulaması |
| `tests` | Birim testleri |
| `docs` | Mimari notlar, `HANDOFF.md`, `DECISIONS.md` |

## Durum

Aşama 0: iskelet, pencere + ana döngü, log, zamanlayıcı, test altyapısı.
