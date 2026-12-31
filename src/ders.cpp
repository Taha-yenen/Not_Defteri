#include "ders.hpp"

#include <utility>

namespace okul {

    DersTanimi::DersTanimi(
        std::string kod,
        std::string ad,
        int kredi
    )
        : kod_(std::move(kod)),
          ad_(std::move(ad)),
          kredi_(kredi) {
    }

    const std::string& DersTanimi::kod() const {
        return kod_;
    }

    const std::string& DersTanimi::ad() const {
        return ad_;
    }

    int DersTanimi::kredi() const {
        return kredi_;
    }

    bool DersTanimi::gecerliMi() const {
        return !kod_.empty() && !ad_.empty() && kredi_ > 0;
    }

}
