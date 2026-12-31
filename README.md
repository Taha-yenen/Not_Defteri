# NotDefteri — Öğrenci Not Yönetim Sistemi

Karadeniz Teknik Üniversitesi Bilgisayar Bilimleri Bölümü  
**Yazılım Geliştirme I (BILB2001)** — 2026–2027 Güz Yarıyılı C++20 Dönem Projesi

## Proje Açıklaması

NotDefteri, öğrencilerin derslerini ve değerlendirme notlarını (sınav, ödev, proje) yöneten; her değerlendirmeyi kendi kuralına göre puanlayarak ağırlıklı ders ortalaması, harf notu ve kredi ağırlıklı genel not ortalamasını (GANO) hesaplayan bir konsol uygulamasıdır.

### Desteklenen İşlemler
- Öğrenci ekleme (9 haneli numara ve ad/soyad doğrulaması)
- Ders tanımlama (`shared_ptr<const DersTanimi>` ile paylaşım)
- Derse kayıt
- Sınav, ödev (gecikme günü başına 10 puan kesinti) ve proje (%40 rapor, %60 sunum) notu ekleme
- Ders ortalaması, harf notu ve GANO hesaplama
- Karne gösterme ve ders raporu (ortalama, en yüksek, en düşük)
- Örnek veri yükleme

## Ekip Üyeleri
- **Taha Yenen** — 453723123

## Kullanılan Teknolojiler
- C++20 (`-Wall -Wextra -pedantic` / MSVC `/W4`)
- CMake 3.20+
- Akıllı işaretçiler (`std::unique_ptr`, `std::shared_ptr`)
- Kendi şablon kabımız: `Liste<T>` ve yineleyicisi

## Klasör Yapısı

```text
Not_Defteri/
├── CMakeLists.txt
├── .gitignore
├── README.md
├── docs/
│   ├── rapor.md
│   ├── rapor.pdf
│   └── sinif-diyagrami.png
├── include/
│   ├── degerlendirme.hpp
│   ├── ders.hpp
│   ├── ders_kaydi.hpp
│   ├── karne.hpp
│   ├── liste.hpp
│   ├── not_defteri.hpp
│   └── ogrenci.hpp
├── src/
│   ├── degerlendirme.cpp
│   ├── ders.cpp
│   ├── ders_kaydi.cpp
│   ├── karne.cpp
│   ├── main.cpp
│   ├── not_defteri.cpp
│   └── ogrenci.cpp
└── tests/
    └── testler.cpp
```

## Derleme, Çalıştırma ve Testler

### macOS / Linux
```bash
cmake -S . -B build
cmake --build build
./build/Not_Defteri
ctest --test-dir build --output-on-failure
```

### Windows (PowerShell / MSVC)
```powershell
cmake -S . -B build
cmake --build build --config Debug
.\build\Debug\Not_Defteri.exe
ctest --test-dir build -C Debug --output-on-failure
```

## Örnek Veri
Menüden **7 (Örnek veri yükle)** ve ardından **5 (Karne göster)** seçilip `453723123` girildiğinde **Taha Yenen** için örnek karne ve GANO çıktısı görüntülenir.

## Demo Videosu
- Bağlantı: `[Demo videosu bağlantısını buraya ekleyin]`
