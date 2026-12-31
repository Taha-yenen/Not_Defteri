#ifndef NOTDEFTERI_LISTE_HPP
#define NOTDEFTERI_LISTE_HPP

#include <cstddef>
#include <memory>
#include <utility>

namespace okul {

template <typename T>
class Liste {
private:
    struct Dugum {
        T deger;
        std::unique_ptr<Dugum> sonraki;

        explicit Dugum(const T& deger)
            : deger(deger),
              sonraki(nullptr) {
        }
    };

public:
    class iterator {
    public:
        explicit iterator(Dugum* dugum)
            : dugum_(dugum) {
        }

        T& operator*() const {
            return dugum_->deger;
        }

        iterator& operator++() {
            if (dugum_ != nullptr) {
                dugum_ = dugum_->sonraki.get();
            }

            return *this;
        }

        bool operator!=(const iterator& diger) const {
            return dugum_ != diger.dugum_;
        }

    private:
        Dugum* dugum_;
    };

    class const_iterator {
    public:
        explicit const_iterator(const Dugum* dugum)
            : dugum_(dugum) {
        }

        const T& operator*() const {
            return dugum_->deger;
        }

        const_iterator& operator++() {
            if (dugum_ != nullptr) {
                dugum_ = dugum_->sonraki.get();
            }

            return *this;
        }

        bool operator!=(const const_iterator& diger) const {
            return dugum_ != diger.dugum_;
        }

    private:
        const Dugum* dugum_;
    };

    Liste() = default;

    void ekleSona(const T& deger) {
        auto yeni = std::make_unique<Dugum>(deger);
        Dugum* hamGostergeci = yeni.get();

        if (bas_ == nullptr) {
            bas_ = std::move(yeni);
        } else {
            son_->sonraki = std::move(yeni);
        }

        son_ = hamGostergeci;
        ++boyut_;
    }

    bool bosMu() const {
        return boyut_ == 0;
    }

    std::size_t boyut() const {
        return boyut_;
    }

    iterator begin() {
        return iterator(bas_.get());
    }

    iterator end() {
        return iterator(nullptr);
    }

    const_iterator begin() const {
        return const_iterator(bas_.get());
    }

    const_iterator end() const {
        return const_iterator(nullptr);
    }

private:
    std::unique_ptr<Dugum> bas_;
    Dugum* son_ = nullptr;
    std::size_t boyut_ = 0;
};

}

#endif
