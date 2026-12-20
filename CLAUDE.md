# CLAUDE.md — Game-Engine- Ortak Geliştirme Kuralları

Bu proje **iki geliştirici** tarafından, her biri **kendi Claude hesabıyla** geliştirilen gelişmiş bir oyun motorudur.
Her iki Claude oturumu da bu dosyayı en başta okumalı ve kurallara uymalıdır.

- Repo: https://github.com/yigido213/Game-Engine-
- Geliştirici A: yigido213 (Claude hesabı A)
- Geliştirici B: arkadaşı (Claude hesabı B)

## 1. Altın Kurallar

1. **Başlamadan önce** `git pull --rebase origin main` çalıştır, sonra `CLAUDE.md` ve `docs/HANDOFF.md` dosyalarını oku.
2. **Doğrudan `main` branch'ine push etme.** Her iş için ayrı branch aç, Pull Request ile birleştir.
3. **Başkasının sahip olduğu modüle dokunma** (bkz. Bölüm 3). Gerekirse `docs/HANDOFF.md`'ye not düş veya PR yorumunda sor.
4. **Küçük, sık commit at.** Bir commit = bir mantıksal değişiklik.
5. **Derlenmeyen / testi geçmeyen kod `main`'e girmez.**
6. **Emin değilsen sor.** Mimariyi etkileyen kararları tek başına verme; `docs/DECISIONS.md`'ye yaz ve diğer tarafın onayını bekle.
7. **Gizli bilgi commit'leme** (API anahtarı, token, şifre, kişisel yol).

## 2. Git İş Akışı

- Branch isimleri: `feature/<modül>-<kısa-açıklama>`, `fix/<modül>-<kısa-açıklama>`, `refactor/...`, `docs/...`
  - Örnek: `feature/renderer-vulkan-backend`
- Commit mesajları (Conventional Commits):
  - `feat(renderer): swapchain oluşturma eklendi`
  - `fix(ecs): entity silme sırasında oluşan çökme düzeltildi`
  - `refactor`, `docs`, `test`, `chore`, `perf`
- Merge öncesi: branch'i güncel `main` üzerine rebase et, çakışmaları çöz, derle ve testleri çalıştır.
- Force push yalnızca **kendi feature branch'inde** yapılabilir, `main`'de asla.
- Büyük dosyalar (modeller, dokular, ses) için Git LFS kullan; binary dosyaları gereksiz yere repoya ekleme.

## 3. Modül Sahipliği (çakışmayı önlemek için)

Aynı dosyada iki kişi aynı anda çalışmamalı. Sahiplik tablosu proje ilerledikçe güncellenir:

| Modül | Sahip | Not |
|-------|-------|-----|
| core (bellek, log, matematik) | A | |
| renderer | A | |
| ecs / scene | B | |
| physics | B | |
| audio | B | |
| input / window / platform | A | |
| editor / tooling | ortak | PR ile, önce HANDOFF'a yaz |

> Bu tablo başlangıç önerisidir; iki geliştirici anlaşınca değiştirin.

Bir modülün **public API'sini** (header / interface) değiştirmek istiyorsan önce sahibine haber ver (`docs/HANDOFF.md` veya PR).

## 4. İki Claude Arasında İletişim: `docs/HANDOFF.md`

Claude oturumları birbirinin konuşmasını göremez. Bu yüzden tüm koordinasyon repo içinden yapılır:

- Her oturumun **sonunda** `docs/HANDOFF.md` dosyasına şunları yaz:
  - Ne yapıldı (kısa)
  - Hangi branch / PR
  - Yarım kalan işler
  - Diğer tarafın bilmesi gereken API / davranış değişiklikleri
  - Bilinen hatalar
- Her oturumun **başında** bu dosyayı oku.
- Mimari kararlar `docs/DECISIONS.md` içine tarih ve gerekçeyle eklenir (kısa ADR formatı).
- Yeni girdiler dosyanın **en üstüne** eklenir, eski girdiler silinmez (çok uzarsa `docs/archive/` altına taşı).

## 5. Kod Standartları

> Teknoloji yığını belirlendiğinde bu bölüm doldurulacak. Şimdilik genel kurallar:

- **Dil / Build sistemi:** _(belirlenecek: ör. C++20 + CMake, Rust + Cargo)_
- **Hedef platformlar:** _(belirlenecek: ör. Windows, Linux)_
- **Grafik API:** _(belirlenecek: ör. Vulkan, OpenGL, DX12)_
- Tutarlı isimlendirme: tip isimleri `PascalCase`, fonksiyon/değişkenler projenin seçtiği tek bir stile uyar.
- Bir formatter + linter seç ve repoya config dosyasını ekle (`.clang-format`, `rustfmt.toml` vb.); herkes aynı formatı kullanır.
- Her public fonksiyon / sınıf için kısa dokümantasyon yorumu yaz.
- Performans-kritik yollarda (render döngüsü, ECS sorguları) gereksiz allocation, kopya ve kilit kullanma; ölçmeden optimize etme.
- Platforma özgü kod `platform/` altında soyutlanmış olmalı.
- Magic number kullanma, sabit olarak tanımla.
- TODO bırakırsan: `// TODO(A|B): açıklama`

## 6. Test ve Doğrulama

- Her yeni sistem için en az birim testi ekle (matematik, ECS, serileştirme vb. kolay test edilenler öncelikli).
- PR açmadan önce: derle → testleri çalıştır → (varsa) örnek sahneyi çalıştırıp doğrula.
- Bir şeyi "çalışıyor" diye raporlamadan önce gerçekten çalıştırıp doğrula. Doğrulayamadıysan bunu açıkça belirt.

## 7. Klasör Yapısı (başlangıç önerisi)

```
Game-Engine-/
├── CLAUDE.md
├── README.md
├── docs/
│   ├── HANDOFF.md
│   ├── DECISIONS.md
│   └── architecture/
├── engine/
│   ├── core/
│   ├── platform/
│   ├── renderer/
│   ├── ecs/
│   ├── physics/
│   └── audio/
├── editor/
├── samples/
├── tests/
├── third_party/
└── tools/
```

Yeni üst seviye klasör eklemeden önce diğer tarafla konuş.

## 8. Claude'a Özel Çalışma Kuralları

- Büyük bir göreve başlamadan önce kısa bir plan çıkar, mimariyi etkiliyorsa kullanıcıya göster.
- Kapsam dışına çıkma: istenmeyen refactor veya dosya silme yapma.
- Mevcut kodun stilini koru; yeni bağımlılık eklemeden önce kullanıcıya sor (lisans + build etkisi).
- Diğer geliştiricinin branch'indeki veya modülündeki işi bozma/üzerine yazma.
- Her oturum sonunda: özet çıkar, `docs/HANDOFF.md`'yi güncelle, değişiklikleri commit'le.
- Belirsizlik varsa varsayım yapıp ilerlemek yerine varsayımı açıkça yaz ve gerekiyorsa sor.

## 9. Lisans ve Üçüncü Parti Kod

- Üçüncü parti kütüphaneler `third_party/` altına, lisansıyla birlikte eklenir.
- Lisansı belirsiz kod veya asset repoya eklenmez.
