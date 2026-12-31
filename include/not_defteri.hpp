#ifndef NOTDEFTERI_NOT_DEFTERI_HPP
#define NOTDEFTERI_NOT_DEFTERI_HPP

#include "ders.hpp"
#include "ders_kaydi.hpp"
#include "karne.hpp"
#include "liste.hpp"
#include "ogrenci.hpp"

#include <memory>
#include <string>
#include <vector>

namespace okul {

    class NotDefteri {
    public:
        void dersRaporu(const std::string& dersKodu) const;

        bool ogrenciEkle(const Ogrenci& ogrenci);


        std::shared_ptr<DersTanimi> dersEkle(
            const std::string& kod,
            const std::string& ad,
            int kredi
        );

        std::shared_ptr<DersKaydi> derseKaydet(
            const std::string& numara,
            const std::shared_ptr<DersTanimi>& ders
        );

        std::shared_ptr<Karne> karneBul(
            const std::string& numara
        ) const;

        std::shared_ptr<DersTanimi> dersBul(
            const std::string& kod
        ) const;

        void ornekVeriEkle() ;

        const Liste<Ogrenci>& ogrenciler() const;
        const std::vector<std::shared_ptr<DersTanimi>>& dersler() const;

    private:
        const std::vector<std::shared_ptr<Karne>>& karneler() const;
        Liste<Ogrenci> ogrenciler_;
        std::vector<std::shared_ptr<DersTanimi>> dersler_;
        std::vector<std::shared_ptr<Karne>> karneler_;
    };

}

#endif
