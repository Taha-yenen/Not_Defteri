//
// Created by hayta on 23.12.2026.
//
#include "ogrenci.hpp"

#include <cctype>
#include <utility>

namespace okul {

    Ogrenci::Ogrenci(
        std::string numara,
        std::string ad,
        std::string soyad
    )
        : numara_(std::move(numara)),
          ad_(std::move(ad)),
          soyad_(std::move(soyad)) {
    }

    const std::string& Ogrenci::numara() const {
        return numara_;
    }

    const std::string& Ogrenci::ad() const {
        return ad_;
    }

    const std::string& Ogrenci::soyad() const {
        return soyad_;
    }

    bool Ogrenci::gecerliMi() const {
        if (numara_.size() != 9 || ad_.empty() || soyad_.empty()) {
            return false;
        }

        for (char karakter : numara_) {
            if (!std::isdigit(static_cast<unsigned char>(karakter))) {
                return false;
            }
        }

        return true;
    }

    bool Ogrenci::operator==(const Ogrenci& diger) const {
        return numara_ == diger.numara_;
    }

    auto Ogrenci::operator<=>(const Ogrenci& diger) const {
        return numara_ <=> diger.numara_;
    }

    std::ostream& operator<<(
        std::ostream& os,
        const Ogrenci& ogrenci
    ) {
        os << ogrenci.ad_ << ' '
           << ogrenci.soyad_ << " ("
           << ogrenci.numara_ << ')';

        return os;
    }

}
