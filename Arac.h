#ifndef ARAC_H
#define ARAC_H

#include <iostream>
#include <string>
#include "Ucret.h"

// ---------------------------------------------------------------------------
// Arac: SOYUT taban sinif (saf sanal fonksiyonlar iceriyor, nesnesi uretilemez).
// Otomobil, Minibus ve Kamyonet bu siniftan turer. Her tur ucreti kendi
// kuralina gore hesaplar -> calisma zamani polimorfizmi (Arac* uzerinden).
// ---------------------------------------------------------------------------
class Arac {
protected:                       // turemis siniflar da erisebilsin diye protected
    std::string plaka;
    std::string marka;
    double gunlukUcret;
    bool musait;

private:
    static int aracSayisi;       // yasayan Arac nesnesi sayisi (ctor/dtor zincirini gosterir)

public:
    Arac(const std::string& plaka, const std::string& marka, double gunlukUcret);

    // Sanal yikici: Arac* uzerinden delete edildiginde turemis sinifin
    // yikicisi da calissin (bellek guvenligi).
    virtual ~Arac();

    // --- Saf sanal fonksiyonlar: her turemis sinif doldurmak zorunda ---
    virtual Ucret ucretHesapla(int gun) const = 0;     // tura gore ucret kurali
    virtual std::string tur() const = 0;               // "Otomobil", "Minibus" ...
    virtual std::string ozellikler() const = 0;        // ekranda gosterilecek ozel alanlar
    virtual std::string ekAlanlar() const = 0;         // dosyaya yazilacak ozel alanlar ("|" ile ayrili)

    // Ortak davranis
    virtual void yazdir(std::ostream& os) const;
    std::string dosyaSatiri() const;

    // Getter / setter (const olanlar nesneyi degistirmez)
    const std::string& getPlaka() const;
    const std::string& getMarka() const;
    double getGunlukUcret() const;
    bool getMusait() const;
    void setMusait(bool durum);

    static int getAracSayisi();
};

std::ostream& operator<<(std::ostream& os, const Arac& a);

// ---------------------------------------------------------------------------
// Otomobil: tek seviyeli kalitim (Arac -> Otomobil).
// 7 gun ve uzeri kiralamalarda %10 indirim uygular.
// ---------------------------------------------------------------------------
class Otomobil : public Arac {
protected:
    int koltukSayisi;

public:
    Otomobil(const std::string& plaka, const std::string& marka,
             double gunlukUcret, int koltukSayisi);
    virtual ~Otomobil();

    virtual Ucret ucretHesapla(int gun) const;
    virtual std::string tur() const;
    virtual std::string ozellikler() const;
    virtual std::string ekAlanlar() const;
};

// ---------------------------------------------------------------------------
// LuksOtomobil: cok seviyeli kalitim (Arac -> Otomobil -> LuksOtomobil).
// Otomobil ucretine gunluk sofor hizmeti bedeli eklenir.
// ---------------------------------------------------------------------------
class LuksOtomobil : public Otomobil {
private:
    double soforGunluk;

public:
    LuksOtomobil(const std::string& plaka, const std::string& marka,
                 double gunlukUcret, int koltukSayisi, double soforGunluk);
    virtual ~LuksOtomobil();

    virtual Ucret ucretHesapla(int gun) const;
    virtual std::string tur() const;
    virtual std::string ozellikler() const;
    virtual std::string ekAlanlar() const;
};

// ---------------------------------------------------------------------------
// Minibus: hiyerarsik kalitim (Arac'in ikinci alt sinifi).
// Gunluk ucrete yolcu kapasitesi basina ek bedel eklenir.
// ---------------------------------------------------------------------------
class Minibus : public Arac {
private:
    int yolcuKapasitesi;

public:
    Minibus(const std::string& plaka, const std::string& marka,
            double gunlukUcret, int yolcuKapasitesi);
    virtual ~Minibus();

    virtual Ucret ucretHesapla(int gun) const;
    virtual std::string tur() const;
    virtual std::string ozellikler() const;
    virtual std::string ekAlanlar() const;
};

// ---------------------------------------------------------------------------
// Kamyonet: hiyerarsik kalitim (Arac'in ucuncu alt sinifi).
// Gunluk ucrete tasima kapasitesine (kg) gore ek bedel eklenir.
// ---------------------------------------------------------------------------
class Kamyonet : public Arac {
private:
    double yukKapasitesiKg;

public:
    Kamyonet(const std::string& plaka, const std::string& marka,
             double gunlukUcret, double yukKapasitesiKg);
    virtual ~Kamyonet();

    virtual Ucret ucretHesapla(int gun) const;
    virtual std::string tur() const;
    virtual std::string ozellikler() const;
    virtual std::string ekAlanlar() const;
};

#endif
