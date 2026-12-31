#include "karne.hpp"

#include <utility>

namespace okul {

    std::string harfNotu(double ortalama) {
        if (ortalama >= 90.0) {
            return "AA";
        }
        if (ortalama >= 85.0) {
            return "BA";
        }
        if (ortalama >= 80.0) {
            return "BB";
        }
        if (ortalama >= 75.0) {
            return "CB";
        }
        if (ortalama >= 70.0) {
            return "CC";
        }
        if (ortalama >= 65.0) {
            return "DC";
        }
        if (ortalama >= 60.0) {
            return "DD";
        }
        if (ortalama >= 50.0) {
            return "FD";
        }

        return "FF";
    }

    double harfPuani(const std::string& harf) {
        if (harf == "AA") return 4.0;
        if (harf == "BA") return 3.5;
        if (harf == "BB") return 3.0;
        if (harf == "CB") return 2.5;
        if (harf == "CC") return 2.0;
        if (harf == "DC") return 1.5;
        if (harf == "DD") return 1.0;
        if (harf == "FD") return 0.5;

        return 0.0;
    }

    Karne::Karne(Ogrenci ogrenci)
        : ogrenci_(std::move(ogrenci)) {
    }

    void Karne::dersEkle(std::shared_ptr<DersKaydi> kayit) {
        if (kayit == nullptr) {
            return;
        }

        if (dersKaydiVarMi(kayit->ders().kod())) {
            return;
        }

        dersler_.push_back(std::move(kayit));
    }

    bool Karne::dersKaydiVarMi(const std::string& dersKodu) const {
        for (const auto& kayit : dersler_) {
            if (kayit->ders().kod() == dersKodu) {
                return true;
            }
        }

        return false;
    }

    const Ogrenci& Karne::ogrenci() const {
        return ogrenci_;
    }

    const std::vector<std::shared_ptr<DersKaydi>>&
    Karne::dersler() const {
        return dersler_;
    }

    double Karne::gano() const {
        double toplamPuan = 0.0;
        int toplamKredi = 0;

        for (const auto& kayit : dersler_) {
            const std::string harf = harfNotu(kayit->ortalama());
            const int kredi = kayit->ders().kredi();

            toplamPuan += harfPuani(harf) * kredi;
            toplamKredi += kredi;
        }

        if (toplamKredi == 0) {
            return 0.0;
        }

        return toplamPuan / toplamKredi;
    }

}
