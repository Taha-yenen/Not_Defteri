#ifndef NOTDEFTERI_OGRENCI_HPP
#define NOTDEFTERI_OGRENCI_HPP

#include <compare>
#include <iostream>
#include <string>

namespace okul {

    class Ogrenci {
    public:
        Ogrenci(std::string numara, std::string ad, std::string soyad);

        const std::string& numara() const;
        const std::string& ad() const;
        const std::string& soyad() const;

        bool gecerliMi() const;

        bool operator==(const Ogrenci& diger) const;
        auto operator<=>(const Ogrenci& diger) const;

        friend std::ostream& operator<<(
            std::ostream& os,
            const Ogrenci& ogrenci
        );

    private:
        std::string numara_;
        std::string ad_;
        std::string soyad_;
    };

}

#endif
