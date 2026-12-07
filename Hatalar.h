#ifndef HATALAR_H
#define HATALAR_H

#include <stdexcept>
#include <string>

// Projeye ozel istisna siniflari.
// Hepsi KiralamaHatasi'ndan, o da std::runtime_error'dan turer (kalitim zinciri).
// Boylece main() icinde tek bir catch ile hepsi yakalanabilir.

class KiralamaHatasi : public std::runtime_error {
public:
    explicit KiralamaHatasi(const std::string& mesaj) : std::runtime_error(mesaj) {}
};

// Kullanici harf yazilmasi gereken yere sayi, sayi yazilmasi gereken yere harf vb. girdiginde
class GecersizGirdiHatasi : public KiralamaHatasi {
public:
    explicit GecersizGirdiHatasi(const std::string& mesaj) : KiralamaHatasi(mesaj) {}
};

class AracBulunamadiHatasi : public KiralamaHatasi {
public:
    explicit AracBulunamadiHatasi(const std::string& mesaj) : KiralamaHatasi(mesaj) {}
};

class MusteriBulunamadiHatasi : public KiralamaHatasi {
public:
    explicit MusteriBulunamadiHatasi(const std::string& mesaj) : KiralamaHatasi(mesaj) {}
};

// Arac zaten kirada iken kiralanmak veya silinmek istendiginde
class AracMusaitDegilHatasi : public KiralamaHatasi {
public:
    explicit AracMusaitDegilHatasi(const std::string& mesaj) : KiralamaHatasi(mesaj) {}
};

class DosyaHatasi : public KiralamaHatasi {
public:
    explicit DosyaHatasi(const std::string& mesaj) : KiralamaHatasi(mesaj) {}
};

// Girdi akisi kapandiginda (Ctrl+D / Ctrl+Z) programdan duzgunce cikmak icin
class GirisKapandiHatasi : public KiralamaHatasi {
public:
    GirisKapandiHatasi() : KiralamaHatasi("Girdi akisi kapandi.") {}
};

#endif
