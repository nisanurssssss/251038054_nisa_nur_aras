#include "Arac.h"
#include <iomanip>
#include <sstream>

// ===========================================================================
// Arac (soyut taban sinif)
// ===========================================================================
int Arac::aracSayisi = 0;

Arac::Arac(const std::string& plaka, const std::string& marka, double gunlukUcret) {
    // Parametre adlari uye adlariyla ayni oldugu icin this-> kullaniyoruz
    this->plaka = plaka;
    this->marka = marka;
    this->gunlukUcret = gunlukUcret;
    this->musait = true;
    ++aracSayisi;
}

Arac::~Arac() {
    --aracSayisi;
}

void Arac::yazdir(std::ostream& os) const {
    os << std::left << std::setw(13) << tur()
       << std::setw(11) << plaka
       << std::setw(14) << marka
       << std::right << std::setw(9) << Ucret(gunlukUcret) << "/gun  "
       << std::left << std::setw(8) << (musait ? "Musait" : "Kirada")
       << ozellikler();
}

std::string Arac::dosyaSatiri() const {
    // Format: tur|plaka|marka|gunlukUcret|musait|ozel alanlar...
    std::ostringstream ss;
    ss << std::fixed << std::setprecision(2);
    ss << tur() << '|' << plaka << '|' << marka << '|'
       << gunlukUcret << '|' << (musait ? 1 : 0) << '|' << ekAlanlar();
    return ss.str();
}

const std::string& Arac::getPlaka() const { return plaka; }
const std::string& Arac::getMarka() const { return marka; }
double Arac::getGunlukUcret() const { return gunlukUcret; }
bool Arac::getMusait() const { return musait; }
void Arac::setMusait(bool durum) { this->musait = durum; }
int Arac::getAracSayisi() { return aracSayisi; }

std::ostream& operator<<(std::ostream& os, const Arac& a) {
    a.yazdir(os);     // sanal fonksiyon: gercek nesne hangi turse onun davranisi calisir
    return os;
}

// ===========================================================================
// Otomobil
// ===========================================================================
Otomobil::Otomobil(const std::string& plaka, const std::string& marka,
                   double gunlukUcret, int koltukSayisi)
    : Arac(plaka, marka, gunlukUcret) {   // once taban sinif ctor'u calisir
    this->koltukSayisi = koltukSayisi;
}

Otomobil::~Otomobil() {}

Ucret Otomobil::ucretHesapla(int gun) const {
    Ucret toplam = Ucret(gunlukUcret) * gun;
    if (gun >= 7) {
        // Haftalik indirim: %10
        toplam = Ucret(toplam.getTutar() * 0.90);
    }
    return toplam;
}

std::string Otomobil::tur() const { return "Otomobil"; }

std::string Otomobil::ozellikler() const {
    std::ostringstream ss;
    ss << koltukSayisi << " koltuk";
    return ss.str();
}

std::string Otomobil::ekAlanlar() const {
    std::ostringstream ss;
    ss << koltukSayisi;
    return ss.str();
}

// ===========================================================================
// LuksOtomobil (Arac -> Otomobil -> LuksOtomobil)
// ===========================================================================
LuksOtomobil::LuksOtomobil(const std::string& plaka, const std::string& marka,
                           double gunlukUcret, int koltukSayisi, double soforGunluk)
    : Otomobil(plaka, marka, gunlukUcret, koltukSayisi) {
    this->soforGunluk = soforGunluk;
}

LuksOtomobil::~LuksOtomobil() {}

Ucret LuksOtomobil::ucretHesapla(int gun) const {
    // Otomobil'in hesabi + gunluk sofor bedeli (operator+ ve operator* kullaniliyor)
    return Otomobil::ucretHesapla(gun) + Ucret(soforGunluk) * gun;
}

std::string LuksOtomobil::tur() const { return "LuksOtomobil"; }

std::string LuksOtomobil::ozellikler() const {
    std::ostringstream ss;
    ss << koltukSayisi << " koltuk, sofor " << Ucret(soforGunluk) << "/gun";
    return ss.str();
}

std::string LuksOtomobil::ekAlanlar() const {
    std::ostringstream ss;
    ss << std::fixed << std::setprecision(2);
    ss << koltukSayisi << '|' << soforGunluk;
    return ss.str();
}

// ===========================================================================
// Minibus
// ===========================================================================
Minibus::Minibus(const std::string& plaka, const std::string& marka,
                 double gunlukUcret, int yolcuKapasitesi)
    : Arac(plaka, marka, gunlukUcret) {
    this->yolcuKapasitesi = yolcuKapasitesi;
}

Minibus::~Minibus() {}

Ucret Minibus::ucretHesapla(int gun) const {
    const double yolcuBasiEk = 2.0;   // yolcu kapasitesi basina gunluk ek bedel
    Ucret tabanUcret = Ucret(gunlukUcret) * gun;
    Ucret kapasiteEki = Ucret(yolcuBasiEk * yolcuKapasitesi) * gun;
    return tabanUcret + kapasiteEki;
}

std::string Minibus::tur() const { return "Minibus"; }

std::string Minibus::ozellikler() const {
    std::ostringstream ss;
    ss << yolcuKapasitesi << " yolcu";
    return ss.str();
}

std::string Minibus::ekAlanlar() const {
    std::ostringstream ss;
    ss << yolcuKapasitesi;
    return ss.str();
}

// ===========================================================================
// Kamyonet
// ===========================================================================
Kamyonet::Kamyonet(const std::string& plaka, const std::string& marka,
                   double gunlukUcret, double yukKapasitesiKg)
    : Arac(plaka, marka, gunlukUcret) {
    this->yukKapasitesiKg = yukKapasitesiKg;
}

Kamyonet::~Kamyonet() {}

Ucret Kamyonet::ucretHesapla(int gun) const {
    const double yuzKgBasiEk = 5.0;   // her 100 kg kapasite icin gunluk ek bedel
    Ucret tabanUcret = Ucret(gunlukUcret) * gun;
    Ucret yukEki = Ucret((yukKapasitesiKg / 100.0) * yuzKgBasiEk) * gun;
    return tabanUcret + yukEki;
}

std::string Kamyonet::tur() const { return "Kamyonet"; }

std::string Kamyonet::ozellikler() const {
    std::ostringstream ss;
    ss << yukKapasitesiKg << " kg yuk";
    return ss.str();
}

std::string Kamyonet::ekAlanlar() const {
    std::ostringstream ss;
    ss << std::fixed << std::setprecision(2) << yukKapasitesiKg;
    return ss.str();
}
