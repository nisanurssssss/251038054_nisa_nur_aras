#include "Musteri.h"
#include <cstring>

char* Musteri::kopyala(const char* kaynak) {
    if (kaynak == NULL) kaynak = "";
    std::size_t uzunluk = std::strlen(kaynak);
    char* yeni = new char[uzunluk + 1];
    std::memcpy(yeni, kaynak, uzunluk + 1);   // sonlandirici '\0' dahil
    return yeni;
}

Musteri::Musteri(int id, const char* ad, const std::string& telefon) {
    this->id = id;
    this->ad = kopyala(ad);
    this->telefon = telefon;
}

// Kopya yapici: isaretciyi kopyalamak yerine gosterdigi veriyi kopyalar (derin kopya)
Musteri::Musteri(const Musteri& diger) {
    this->id = diger.id;
    this->ad = kopyala(diger.ad);
    this->telefon = diger.telefon;
}

// Atama operatoru
Musteri& Musteri::operator=(const Musteri& diger) {
    if (this != &diger) {                 // kendine atama (m = m) kontrolu
        char* yeniAd = kopyala(diger.ad); // once yeni kopyayi olustur (hata olursa eski veri bozulmaz)
        delete[] this->ad;                // sonra eskisini serbest birak
        this->ad = yeniAd;
        this->id = diger.id;
        this->telefon = diger.telefon;
    }
    return *this;
}

Musteri::~Musteri() {
    delete[] ad;
}

int Musteri::getId() const { return id; }
const char* Musteri::getAd() const { return ad; }
const std::string& Musteri::getTelefon() const { return telefon; }

bool Musteri::operator==(const Musteri& diger) const {
    return id == diger.id;
}

std::ostream& operator<<(std::ostream& os, const Musteri& m) {
    os << "No: " << m.id << " | " << m.ad << " | Tel: " << m.telefon;
    return os;
}
