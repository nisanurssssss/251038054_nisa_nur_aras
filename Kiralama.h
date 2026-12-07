#ifndef KIRALAMA_H
#define KIRALAMA_H

#include <iostream>
#include <string>
#include "Arac.h"
#include "Musteri.h"
#include "Ucret.h"

// ---------------------------------------------------------------------------
// Kiralama: bir musterinin bir araci belirli gun sayisi icin kiralamasi.
// CONTAINERSHIP (has-a): Kiralama sinifi, uye olarak bir Musteri nesnesi
// ve bir Ucret nesnesi barindirir.
// Arac'a isaretci TUTMAYIZ (arac silinirse dangling pointer olmasin);
// bunun yerine plaka ve tur bilgisini kopyalariz.
// ---------------------------------------------------------------------------
class Kiralama {
private:
    int id;
    Musteri musteri;          // has-a iliskisi (containership)
    std::string plaka;
    std::string aracTuru;
    int gun;
    Ucret ucret;              // has-a iliskisi
    bool aktif;               // true: arac henuz iade edilmedi

public:
    // Yeni kiralama: ucreti arac nesnesine sorarak hesaplar (polimorfizm: Arac& referansi)
    Kiralama(int id, const Musteri& musteri, const Arac& arac, int gun);

    // Dosyadan yukleme icin: tum alanlar hazir geliyor
    Kiralama(int id, const Musteri& musteri, const std::string& plaka,
             const std::string& aracTuru, int gun, const Ucret& ucret, bool aktif);

    int getId() const;
    const Musteri& getMusteri() const;
    const std::string& getPlaka() const;
    int getGun() const;
    const Ucret& getUcret() const;
    bool getAktif() const;

    void iadeEt();                       // kiralamayi kapatir
    std::string dosyaSatiri() const;

    friend std::ostream& operator<<(std::ostream& os, const Kiralama& k);
};

#endif
