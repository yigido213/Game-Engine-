# DECISIONS (ADR)

Yeni kararlar **en üste** eklenir. Format: tarih, karar, gerekçe, alternatifler.

---

## 2026-12-20 — Teknoloji yığını: C++20 + CMake + Vulkan

- **Karar:** Dil C++20, build sistemi CMake (>= 3.24), grafik API'si Vulkan, pencere/girdi için GLFW.
- **Gerekçe:** Profesyonel/AAA motorların standart yığını; düşük seviye kontrol, çok platform (Windows/Linux), Vulkan ile modern GPU özellikleri.
- **Alternatifler:** Rust + wgpu (daha güvenli, ekosistem daha küçük), OpenGL (daha basit ama eski), DX12 (yalnızca Windows).
- **Durum:** Önerildi (Hesap A), Hesap B onayı bekleniyor.

## 2026-12-20 — Test altyapısı: bağımlılıksız mini framework

- **Karar:** Şimdilik `tests/TestFramework.h` ile kendi mini test makrolarımız.
- **Gerekçe:** Erken aşamada ek bağımlılık yok. Proje büyüyünce Catch2 veya doctest'e geçilecek.
