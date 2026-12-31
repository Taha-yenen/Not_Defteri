#ifndef NOTDEFTERI_DEGERLENDIRME_HPP
#define NOTDEFTERI_DEGERLENDIRME_HPP

#include <string>

namespace okul {

    class Degerlendirme {
    public:
        Degerlendirme(std::string ad, double agirlik);
        virtual ~Degerlendirme() = default;

        virtual double puan() const = 0;
        virtual std::string tur() const = 0;

        const std::string& ad() const;
        double agirlik() const;

    protected:
        std::string ad_;
        double agirlik_;
    };

    class Sinav : public Degerlendirme {
    public:
        Sinav(std::string ad, double agirlik, double hamPuan);

        double puan() const override;
        std::string tur() const override;

    private:
        double hamPuan_;
    };

    class Odev : public Degerlendirme {
    public:
        Odev(
            std::string ad,
            double agirlik,
            double hamPuan,
            int gecikmeGun
        );

        double puan() const override;
        std::string tur() const override;

    private:
        double hamPuan_;
        int gecikmeGun_;
    };

    class Proje : public Degerlendirme {
    public:
        Proje(
            std::string ad,
            double agirlik,
            double raporPuani,
            double sunumPuani
        );

        double puan() const override;
        std::string tur() const override;

    private:
        double raporPuani_;
        double sunumPuani_;
    };

}

#endif
