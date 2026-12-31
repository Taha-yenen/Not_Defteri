#include "degerlendirme.hpp"
#include "ders.hpp"
#include "ders_kaydi.hpp"
#include "karne.hpp"
#include "liste.hpp"
#include "not_defteri.hpp"
#include "ogrenci.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>

bool esitMi(double ilk, double ikinci) {
    return std::abs(ilk - ikinci) < 0.001;
}

void ogrenciTesti() {
    const okul::Ogrenci gecerli(
        "202612345",
        "Ayse",
        "Yilmaz"
    );

    assert(gecerli.gecerliMi());

    const okul::Ogrenci kisaNumara(
        "123",
        "Ali",
        "Veli"
    );

    assert(!kisaNumara.gecerliMi());

    const okul::Ogrenci harfliNumara(
        "20261234A",
        "Ali",
        "Veli"
    );

    assert(!harfliNumara.gecerliMi());
}

void degerlendirmeTesti() {
    const okul::Sinav sinav(
        "Sinav",
        40.0,
        75.0
    );

    assert(esitMi(sinav.puan(), 75.0));

    const okul::Odev odev(
        "Odev",
        20.0,
        90.0,
        1
    );

    assert(esitMi(odev.puan(), 80.0));

    const okul::Proje proje(
        "Proje",
        40.0,
        80.0,
        90.0
    );

    assert(esitMi(proje.puan(), 86.0));
}

void dersKaydiTesti() {
    auto ders = std::make_shared<okul::DersTanimi>(
        "BILB2001",
        "Yazilim",
        5
    );

    okul::DersKaydi kayit(ders);

    kayit += std::make_unique<okul::Sinav>(
        "Sinav",
        40.0,
        80.0
    );

    kayit += std::make_unique<okul::Odev>(
        "Odev",
        20.0,
        90.0,
        1
    );

    kayit += std::make_unique<okul::Proje>(
        "Proje",
        40.0,
        85.0,
        90.0
    );

    assert(esitMi(kayit.agirlikToplami(), 100.0));
    assert(kayit.agirliklarTamMi());
    assert(esitMi(kayit.ortalama(), 83.2));
}

void eksikAgirlikTesti() {
    auto ders = std::make_shared<okul::DersTanimi>(
        "BILB2002",
        "Veri",
        4
    );

    okul::DersKaydi kayit(ders);

    kayit += std::make_unique<okul::Sinav>(
        "Sinav",
        40.0,
        80.0
    );

    assert(!kayit.agirliklarTamMi());
    assert(esitMi(kayit.agirlikToplami(), 40.0));
}

void listeTesti() {
    okul::Liste<int> liste;

    assert(liste.bosMu());
    assert(liste.boyut() == 0);

    liste.ekleSona(10);
    liste.ekleSona(20);
    liste.ekleSona(30);

    int toplam = 0;

    for (const auto& sayi : liste) {
        toplam += sayi;
    }

    assert(toplam == 60);
    assert(liste.boyut() == 3);
    assert(!liste.bosMu());
}

void karneTesti() {
    assert(okul::harfNotu(90.0) == "AA");
    assert(okul::harfNotu(82.4) == "BB");
    assert(okul::harfNotu(49.9) == "FF");
}

void notDefteriTesti() {
    okul::NotDefteri notDefteri;

    assert(notDefteri.ogrenciEkle(
        okul::Ogrenci("202612345", "Ayse", "Yilmaz")
    ));
    assert(!notDefteri.ogrenciEkle(
        okul::Ogrenci("202612345", "Ayse", "Yilmaz")
    ));
    auto ders = notDefteri.dersEkle(
        "BILB2001",
        "Yazilim",
        5
    );
    assert(ders != nullptr);
    assert(notDefteri.dersEkle(
        "BILB2001",
        "Yazilim",
        5
    ) == nullptr);
    auto kayit = notDefteri.derseKaydet(
        "202612345",
        ders
    );
    assert(kayit != nullptr);
    assert(notDefteri.derseKaydet(
        "202612345",
        ders
    ) == nullptr);
}
int main() {
    ogrenciTesti();
    degerlendirmeTesti();
    dersKaydiTesti();
    eksikAgirlikTesti();
    listeTesti();
    karneTesti();
    notDefteriTesti();
    std::cout << "Tum testler gecti.\n";
    return 0;
}
