#ifndef NOTDEFTERI_DERS_KAYDI_HPP
#define NOTDEFTERI_DERS_KAYDI_HPP

#include "degerlendirme.hpp"
#include "ders.hpp"

#include <memory>
#include <vector>

namespace okul {

    class DersKaydi {
    public:

        explicit DersKaydi(std::shared_ptr<const DersTanimi> ders);

        DersKaydi& operator+=(std::unique_ptr<Degerlendirme> degerlendirme);
        
        bool agirliklarTamMi() const;
        double ortalama() const;
        double agirlikToplami() const;

        const DersTanimi& ders() const;
        const std::vector<std::unique_ptr<Degerlendirme>>& degerlendirmeler() const;

    private:
        std::shared_ptr<const DersTanimi> ders_;
        std::vector<std::unique_ptr<Degerlendirme>> degerlendirmeler_;
    };

}

#endif
