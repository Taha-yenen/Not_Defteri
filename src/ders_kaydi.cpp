#include "ders_kaydi.hpp"

#include <cmath>
#include <utility>


namespace okul {

    DersKaydi::DersKaydi(std::shared_ptr<const DersTanimi> ders)
        : ders_(std::move(ders)) {
    }

    DersKaydi& DersKaydi::operator+=(
        std::unique_ptr<Degerlendirme> degerlendirme
    ) {
        if (degerlendirme != nullptr) {
            degerlendirmeler_.push_back(std::move(degerlendirme));
        }

        return *this;
    }

    double DersKaydi::ortalama() const {
        double toplam = 0.0;

        for (const auto& degerlendirme : degerlendirmeler_) {
            toplam += degerlendirme->puan()
                * degerlendirme->agirlik() / 100.0;
        }

        return toplam;
    }
    bool DersKaydi::agirliklarTamMi() const {
        return std::abs(agirlikToplami() - 100.0) < 0.001;
    }


    double DersKaydi::agirlikToplami() const {
        double toplam = 0.0;

        for (const auto& degerlendirme : degerlendirmeler_) {
            toplam += degerlendirme->agirlik();
        }

        return toplam;
    }

    const DersTanimi& DersKaydi::ders() const {
        return *ders_;
    }

    const std::vector<std::unique_ptr<Degerlendirme>>&
    DersKaydi::degerlendirmeler() const {
        return degerlendirmeler_;
    }

}
