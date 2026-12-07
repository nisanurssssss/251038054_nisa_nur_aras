#include "Kiralama.h"
#include <iomanip>
#include <sstream>

Kiralama::Kiralama(int id, const Musteri& musteri, const Arac& arac, int gun)
    : musteri(musteri),                 // Musteri'nin kopya yapicisi (derin kopya) calisir
      ucret(arac.ucretHesapla(gun)) {   // sanal fonksiyon: aracin gercek turune gore ucret
    this->id = id;
    this->plaka = arac.getPlaka();
    this->aracTuru = arac.tur();
    this->gun = gun;
    this->aktif = true;
}

Kiralama::Kiralama(int id, const Musteri& musteri, const std::string& plaka,
                   const std::string& aracTuru, int gun, const Ucret& ucret, bool aktif)
    : musteri(musteri), ucret(ucret) {
    this->id = id;
    this->plaka = plaka;
    this->aracTuru = aracTuru;
    this->gun = gun;
    this->aktif = aktif;
}

int Kiralama::getId() const { return id; }
const Musteri& Kiralama::getMusteri() const { return musteri; }
const std::string& Kiralama::getPlaka() const { return plaka; }
int Kiralama::getGun() const { return gun; }
const Ucret& Kiralama::getUcret() const { return ucret; }
bool Kiralama::getAktif() const { return aktif; }

void Kiralama::iadeEt() {
    this->aktif = false;
}

std::string Kiralama::dosyaSatiri() const {
    // Format: id|musteriId|musteriAd|musteriTel|plaka|aracTuru|gun|ucret|aktif
    std::ostringstream ss;
    ss << std::fixed << std::setprecision(2);
    ss << id << '|' << musteri.getId() << '|' << musteri.getAd() << '|'
       << musteri.getTelefon() << '|' << plaka << '|' << aracTuru << '|'
       << gun << '|' << ucret.getTutar() << '|' << (aktif ? 1 : 0);
    return ss.str();
}

std::ostream& operator<<(std::ostream& os, const Kiralama& k) {
    os << std::left << "#" << std::setw(4) << k.id
       << std::setw(18) << k.musteri.getAd()
       << std::setw(11) << k.plaka
       << std::right << std::setw(3) << k.gun << " gun  "
       << std::setw(12) << k.ucret << "  "
       << std::left << (k.aktif ? "DEVAM EDIYOR" : "Iade edildi");
    return os;
}
