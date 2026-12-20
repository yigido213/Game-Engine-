# HANDOFF

Yeni girdiler **en üste** eklenir. Her oturum sonunda güncelleyin.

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
