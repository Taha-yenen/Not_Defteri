#include "not_defteri.hpp"

#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <string>

int menuSecimiOku() {
    int secim = -1;

    while (!(std::cin >> secim)) {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );
        std::cout << "Gecersiz secim. Tekrar girin: ";
    }

    return secim;
}

std::shared_ptr<okul::DersKaydi> kayitBul(
    const std::shared_ptr<okul::Karne>& karne,
    const std::string& dersKodu
) {
    if (karne == nullptr) {
        return nullptr;
    }

    for (const auto& kayit : karne->dersler()) {
        if (kayit->ders().kod() == dersKodu) {
            return kayit;
        }
    }

    return nullptr;
}

void karneGoster(
    const std::shared_ptr<okul::Karne>& karne
) {
    if (karne == nullptr) {
        std::cout << "Ogrenci bulunamadi.\n";
        return;
    }

    std::cout << "\n--- Karne ---\n";
    std::cout << karne->ogrenci() << '\n';

    for (const auto& kayit : karne->dersler()) {
        if (!kayit->agirliklarTamMi()) {
            std::cout << "Uyari: Agirlik toplami 100 degil.\n";
        }

        const double ortalama = kayit->ortalama();

        std::cout << kayit->ders().kod() << " "
                  << kayit->ders().ad()
                  << " (" << kayit->ders().kredi()
                  << " kredi)\n";

        for (const auto& degerlendirme :
             kayit->degerlendirmeler()) {
            std::cout << "  "
                      << degerlendirme->tur()
                      << " "
                      << degerlendirme->ad()
                      << " %"
                      << degerlendirme->agirlik()
                      << " puan "
                      << degerlendirme->puan()
                      << '\n';
             }

        std::cout << "Ortalama: "
                  << std::fixed
                  << std::setprecision(2)
                  << ortalama << '\n';

        std::cout << "Harf: "
                  << okul::harfNotu(ortalama)
                  << "\n\n";
    }

    std::cout << "GANO: "
              << std::fixed
              << std::setprecision(2)
              << karne->gano()
              << '\n';
}

void notGir(okul::NotDefteri& notDefteri) {
    std::string numara;
    std::string dersKodu;
    int tur = 0;
    std::cout << "Ogrenci numarasi: ";
    std::cin >> numara;
    std::cout << "Ders kodu: ";
    std::cin >> dersKodu;
    auto karne = notDefteri.karneBul(numara);
    auto kayit = kayitBul(karne, dersKodu);
    if (kayit == nullptr) {
        std::cout << "Ogrenci veya ders kaydi bulunamadi.\n";
        return;
    }
    std::cout << "1) Sinav\n";
    std::cout << "2) Odev\n";
    std::cout << "3) Proje\n";
    std::cout << "Tur: ";
    std::cin >> tur;
    std::string ad;
    double agirlik = 0.0;
    std::cout << "Degerlendirme adi: ";
    std::cin >> ad;
    std::cout << "Agirlik: ";
    std::cin >> agirlik;
    if (tur == 1) {
        double puan;
        std::cout << "Puan: ";
        std::cin >> puan;
        *kayit += std::make_unique<okul::Sinav>(
            ad, agirlik, puan
        );
    } else if (tur == 2) {
        double hamPuan;
        int gecikme;
        std::cout << "Ham puan: ";
        std::cin >> hamPuan;
        std::cout << "Gecikme gunu: ";
        std::cin >> gecikme;
        *kayit += std::make_unique<okul::Odev>(
            ad, agirlik, hamPuan, gecikme
        );
    } else if (tur == 3) {
        double rapor;
        double sunum;
        std::cout << "Rapor puani: ";
        std::cin >> rapor;
        std::cout << "Sunum puani: ";
        std::cin >> sunum;
        *kayit += std::make_unique<okul::Proje>(
            ad, agirlik, rapor, sunum
        );
    } else {
        std::cout << "Gecersiz degerlendirme turu.\n";
        return;
    }
    std::cout << "Not eklendi.\n";
}
int main() {
    okul::NotDefteri notDefteri;
    int secim = -1;
    do {
        std::cout << "\n====== NotDefteri ======\n";
        std::cout << "1) Ogrenci ekle\n";
        std::cout << "2) Ders tanimla\n";
        std::cout << "3) Derse kaydet\n";
        std::cout << "4) Not gir\n";
        std::cout << "5) Karne goster\n";
        std::cout << "6) Ders raporu\n";
        std::cout << "7) Ornek veri yukle\n";
        std::cout << "0) Cikis\n";
        std::cout << "Seciminiz: ";
        secim = menuSecimiOku();
        if (secim == 1) {
            std::string numara;
            std::string ad;
            std::string soyad;
            std::cout << "Numara: ";
            std::cin >> numara;
            std::cout << "Ad: ";
            std::cin >> ad;
            std::cout << "Soyad: ";
            std::cin >> soyad;
            okul::Ogrenci yeniOgrenci(numara, ad, soyad);
            if (!yeniOgrenci.gecerliMi()) {
                std::cout << "Gecersiz ogrenci bilgisi.\n";

            } else if (notDefteri.ogrenciEkle(yeniOgrenci)) {
                std::cout << "Ogrenci eklendi.\n";
            } else {
                std::cout << "Bu numaraya sahip ogrenci zaten var.\n";
            }

        } else if (secim == 2) {
            std::string kod;
            std::string ad;
            int kredi;
            std::cout << "Ders kodu: ";
            std::cin >> kod;
            std::cout << "Ders adi: ";
            std::cin >> ad;
            std::cout << "Kredi: ";
            std::cin >> kredi;
            if (notDefteri.dersEkle(kod, ad, kredi)) {
                std::cout << "Ders eklendi.\n";
            } else {
                std::cout << "Ders eklenemedi.\n";
            }
        } else if (secim == 3) {
            std::string numara;
            std::string kod;
            std::cout << "Ogrenci numarasi: ";
            std::cin >> numara;
            std::cout << "Ders kodu: ";
            std::cin >> kod;
            auto ders = notDefteri.dersBul(kod);
            auto kayit = notDefteri.derseKaydet(numara, ders);
            if (kayit != nullptr) {
                std::cout << "Derse kayit yapildi.\n";
            } else {
                std::cout << "Kayit yapilamadi.\n";
            }
        } else if (secim == 4) {
            notGir(notDefteri);
        } else if (secim == 5) {
            std::string numara;
            std::cout << "Ogrenci numarasi: ";
            std::cin >> numara;
            karneGoster(notDefteri.karneBul(numara));
        } else if (secim == 6) {
            std::string kod;
            std::cout << "Ders kodu: ";
            std::cin >> kod;
            notDefteri.dersRaporu(kod);
        } else if (secim == 7) {
            notDefteri.ornekVeriEkle();
            std::cout << "Ornek veri yuklendi.\n";
        } else if (secim == 0) {
            std::cout << "Program kapatiliyor.\n";
        } else {
            std::cout << "Gecersiz secim.\n";
        }
    } while (secim != 0);
    return 0;
}
