# DECISIONS (ADR)

Yeni kararlar **en üste** eklenir. Format: tarih, karar, gerekçe, alternatifler.

---

## 2026-12-21 — Input ayrı modül (`engine/input`), GLFW'den bağımsız

- **Karar:** Klavye/fare durumu `ge::Input` sınıfında tutulur; GLFW'ye bağımlı olan yalnızca `platform/Window.cpp` (callback'ler `Input::on*` fonksiyonlarını çağırır). Tuş enum değerleri GLFW ile aynıdır.
- **Gerekçe:** Girdi mantığı pencere/GPU olmadan birim test edilebilir; ileride başka platform katmanı (SDL, test için sahte girdi) eklemek kolay.
- **Bedeli:** Tuş kodları GLFW'ye sabitlenmiş. Başka bir pencere kütüphanesine geçilirse platform katmanında çeviri tablosu gerekir.

## 2026-12-20 — Otomatik güncelleme: PowerShell launcher + `main`'e doğrudan push (geçici)

- **Karar:** Geliştiricinin PC'sinde `Baslat.bat` / `tools/launcher/Launcher.ps1` GitHub `main`'ini her 2 dakikada kontrol eder, yeni commit'leri `git pull --ff-only` ile çeker ve `cmake` ile derler. Hesap B katılana kadar Hesap A `main`'e doğrudan push eder.
- **Gerekçe:** Tek geliştiriciyken PR akışı yavaşlatır; kullanıcı push'ların kendiliğinden PC'ye düşmesini istedi. Dosya kaynak kod olduğu için "güncelleme" = git pull + derleme (binary dağıtımı şimdilik gereksiz).
- **Önlemler:** yerel commit'lenmemiş değişiklik varsa ve sandbox açıksa güncellenmez; `--ff-only` ile yerel iş asla ezilmez.
- **Alternatifler:** GitHub Releases ile binary dağıtımı ve motor içi güncelleyici (renderer + UI hazır olunca düşünülebilir).
- **Sona erme:** Hesap B katılınca PR akışına dönülür (CLAUDE.md'deki istisna kaldırılır).

## 2026-12-20 — Matematik konvansiyonları

- **Karar:** Sütun-öncelikli `Mat4`, sütun vektör, sağ el sistemi (kamera -Z), Vulkan clip uzayı (derinlik [0,1], Y aşağı; projeksiyon matrislerinde çevrilmiş), `Quat` (x,y,z,w). Detaylar `engine/core/include/ge/core/Mat4.h` başındaki yorumda.
- **Gerekçe:** Vulkan'a doğrudan uyum; renderer'da ek düzeltme gerekmez.
## 2026-12-20 — Teknoloji yığını: C++20 + CMake + Vulkan

- **Karar:** Dil C++20, build sistemi CMake (>= 3.24), grafik API'si Vulkan, pencere/girdi için GLFW.
- **Gerekçe:** Profesyonel/AAA motorların standart yığını; düşük seviye kontrol, çok platform (Windows/Linux), Vulkan ile modern GPU özellikleri.
- **Alternatifler:** Rust + wgpu (daha güvenli, ekosistem daha küçük), OpenGL (daha basit ama eski), DX12 (yalnızca Windows).
- **Durum:** Önerildi (Hesap A), Hesap B onayı bekleniyor.

## 2026-12-20 — Test altyapısı: bağımlılıksız mini framework

- **Karar:** Şimdilik `tests/TestFramework.h` ile kendi mini test makrolarımız.
- **Gerekçe:** Erken aşamada ek bağımlılık yok. Proje büyüyünce Catch2 veya doctest'e geçilecek.
