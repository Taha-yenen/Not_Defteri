#ifndef NOTDEFTERI_DERS_HPP
#define NOTDEFTERI_DERS_HPP

#include <string>

namespace okul {

    class DersTanimi {
    public:
        DersTanimi(std::string kod, std::string ad, int kredi);

        const std::string& kod() const;
        const std::string& ad() const;
        int kredi() const;

        bool gecerliMi() const;

    private:
        std::string kod_;
        std::string ad_;
        int kredi_;
    };

}

#endif
