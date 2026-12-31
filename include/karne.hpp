#ifndef NOTDEFTERI_KARNE_HPP
#define NOTDEFTERI_KARNE_HPP

#include "ders_kaydi.hpp"
#include "ogrenci.hpp"

#include <memory>
#include <string>
#include <vector>

namespace okul {

    std::string harfNotu(double ortalama);
    double harfPuani(const std::string& harf);

    class Karne {
    public:
        explicit Karne(Ogrenci ogrenci);

        void dersEkle(std::shared_ptr<DersKaydi> kayit);
        bool dersKaydiVarMi(const std::string& dersKodu) const;

        const Ogrenci& ogrenci() const;
        const std::vector<std::shared_ptr<DersKaydi>>& dersler() const;

        double gano() const;

    private:
        Ogrenci ogrenci_;
        std::vector<std::shared_ptr<DersKaydi>> dersler_;
    };


}

#endif
