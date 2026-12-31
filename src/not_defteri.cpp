#include "not_defteri.hpp"

#include <iostream>
#include <memory>

namespace okul {

    bool NotDefteri::ogrenciEkle(const Ogrenci& ogrenci) {
        if (!ogrenci.gecerliMi()) {
            return false;
        }

        for (const auto& mevcut : ogrenciler_) {
            if (mevcut == ogrenci) {
                return false;
            }
        }

        ogrenciler_.ekleSona(ogrenci);
        karneler_.push_back(std::make_shared<Karne>(ogrenci)
            );
        return true;
    }

    std::shared_ptr<DersTanimi> NotDefteri::dersEkle(
        const std::string& kod,
        const std::string& ad,
        int kredi
    ) {
        if (dersBul(kod) != nullptr) {
            return nullptr;
        }

        auto ders = std::make_shared<DersTanimi>(kod, ad, kredi);

        if (!ders->gecerliMi()) {
            return nullptr;
        }

        dersler_.push_back(ders);
        return ders;
    }

    std::shared_ptr<DersKaydi> NotDefteri::derseKaydet(
        const std::string& numara,
        const std::shared_ptr<DersTanimi>& ders
    ) {
        auto karne = karneBul(numara);

        if (karne == nullptr || ders == nullptr) {
            return nullptr;
        }

        if (karne->dersKaydiVarMi(ders->kod())) {
            return nullptr;
        }

        auto kayit = std::make_shared<DersKaydi>(ders);
        karne->dersEkle(kayit);

        return kayit;
    }

    std::shared_ptr<Karne> NotDefteri::karneBul(
        const std::string& numara
    ) const {
        for (const auto& karne : karneler_) {
            if (karne->ogrenci().numara() == numara) {
                return karne;
            }
        }

        return nullptr;
    }

    std::shared_ptr<DersTanimi> NotDefteri::dersBul(
        const std::string& kod
    ) const {
        for (const auto& ders : dersler_) {
            if (ders->kod() == kod) {
                return ders;
            }
        }

        return nullptr;
    }

    void NotDefteri::ornekVeriEkle() {
        if (!ogrenciler_.bosMu()) {
            return;
        }

        auto ders = dersEkle(
            "BILB2001",
            "Yazilim_Gelistirme",
            57
            );
        ogrenciEkle(
            Ogrenci("202612345", "Ayse", "Yilmaz")
        );
        auto kayit = derseKaydet(
            "202612345",
            ders
        );
        if (kayit == nullptr) {
            return;
        }
        *kayit += std::make_unique<Sinav>(
            "Ara_Sinav", 40.0, 78.0
        );
        *kayit += std::make_unique<Odev>(
            "Lab_Odevi", 20.0, 90.0, 1
        );
        *kayit += std::make_unique<Proje>(
            "Donem_Projesi", 40.0, 85.0, 90.0
        );
    }
    const Liste<Ogrenci>& NotDefteri::ogrenciler() const {
        return ogrenciler_;
    }
    const std::vector<std::shared_ptr<DersTanimi>>&
    NotDefteri::dersler() const {
        return dersler_;
    }
    const std::vector<std::shared_ptr<Karne>>&
    NotDefteri::karneler() const {
        return karneler_;
    }
    void NotDefteri::dersRaporu(
        const std::string& dersKodu
    ) const {
        double toplam = 0.0;
        double enYuksek = 0.0;
        double enDusuk = 100.0;
        int sayac = 0;
        for (const auto& karne : karneler_) {
            for (const auto& kayit : karne->dersler()) {
                if (kayit->ders().kod() == dersKodu) {
                    const double ortalama = kayit->ortalama();
                    toplam += ortalama;
                    if (ortalama > enYuksek) {
                        enYuksek = ortalama;
                    }
                    if (ortalama < enDusuk) {
                        enDusuk = ortalama;
                    }
                    ++sayac;
                }
            }
        }
        if (sayac == 0) {
            std::cout << "Bu derse ait kayit bulunamadi.\n";
            return;
        }
        std::cout << "Ders raporu: " << dersKodu << '\n';
        std::cout << "Ogrenci sayisi: " << sayac << '\n';
        std::cout << "Ortalama: " << toplam / sayac << '\n';
        std::cout << "En yuksek: " << enYuksek << '\n';
        std::cout << "En dusuk: " << enDusuk << '\n';
    }
}
