#include "degerlendirme.hpp"

#include <algorithm>
#include <utility>

namespace okul {

    Degerlendirme::Degerlendirme(
        std::string ad,
        double agirlik
    )
        : ad_(std::move(ad)),
          agirlik_(agirlik) {
    }

    const std::string& Degerlendirme::ad() const {
        return ad_;
    }

    double Degerlendirme::agirlik() const {
        return agirlik_;
    }

    Sinav::Sinav(
        std::string ad,
        double agirlik,
        double hamPuan
    )
        : Degerlendirme(std::move(ad), agirlik),
          hamPuan_(hamPuan) {
    }

    double Sinav::puan() const {
        return std::clamp(hamPuan_, 0.0, 100.0);
    }

    std::string Sinav::tur() const {
        return "Sinav";
    }

    Odev::Odev(
        std::string ad,
        double agirlik,
        double hamPuan,
        int gecikmeGun
    )
        : Degerlendirme(std::move(ad), agirlik),
          hamPuan_(hamPuan),
          gecikmeGun_(gecikmeGun) {
    }

    double Odev::puan() const {
        double sonuc = hamPuan_ - 10.0 * gecikmeGun_;
        return std::clamp(sonuc, 0.0, 100.0);
    }

    std::string Odev::tur() const {
        return "Odev";
    }

    Proje::Proje(
        std::string ad,
        double agirlik,
        double raporPuani,
        double sunumPuani
    )
        : Degerlendirme(std::move(ad), agirlik),
          raporPuani_(raporPuani),
          sunumPuani_(sunumPuani) {
    }

    double Proje::puan() const {
        double sonuc = raporPuani_ * 0.40 + sunumPuani_ * 0.60;
        return std::clamp(sonuc, 0.0, 100.0);
    }

    std::string Proje::tur() const {
        return "Proje";
    }

}
