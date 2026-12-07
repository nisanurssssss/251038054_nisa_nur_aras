#include "KiralamaSistemi.h"
#include "Girdi.h"
#include "Hatalar.h"
#include <fstream>
#include <sstream>

namespace {

const char* ARAC_DOSYASI = "araclar.txt";
const char* MUSTERI_DOSYASI = "musteriler.txt";
const char* KIRALAMA_DOSYASI = "kiralamalar.txt";

// Bir satiri '|' karakterine gore parcalara boler
std::vector<std::string> bol(const std::string& satir) {
    std::vector<std::string> parcalar;
    std::string parca;
    std::istringstream ss(satir);
    while (std::getline(ss, parca, '|')) {
        parcalar.push_back(parca);
    }
    return parcalar;
}

// Dosyadaki metni sayiya cevirir; bozuk veri varsa DosyaHatasi firlatir
int tamSayi(const std::string& s, const std::string& dosya, int satirNo) {
    try {
        return std::stoi(s);
    } catch (const std::exception&) {
        std::ostringstream ss;
        ss << dosya << " satir " << satirNo << ": '" << s << "' tam sayi degil.";
        throw DosyaHatasi(ss.str());
    }
}

double ondalik(const std::string& s, const std::string& dosya, int satirNo) {
    try {
        return std::stod(s);
    } catch (const std::exception&) {
        std::ostringstream ss;
        ss << dosya << " satir " << satirNo << ": '" << s << "' sayi degil.";
        throw DosyaHatasi(ss.str());
    }
}

}  // namespace

KiralamaSistemi::KiralamaSistemi() {
    sonrakiMusteriId = 1;
    sonrakiKiralamaId = 1;
}

KiralamaSistemi::~KiralamaSistemi() {
    aracleriTemizle();
}

void KiralamaSistemi::aracleriTemizle() {
    for (std::size_t i = 0; i < araclar.size(); ++i) {
        delete araclar[i];     // Arac* uzerinden delete -> sanal yikici devreye girer
    }
    araclar.clear();
}

// ---------------------------------------------------------------------------
// Arac islemleri
// ---------------------------------------------------------------------------
Arac* KiralamaSistemi::aracBul(const std::string& plaka) const {
    for (std::size_t i = 0; i < araclar.size(); ++i) {
        if (araclar[i]->getPlaka() == plaka) return araclar[i];
    }
    return NULL;
}

void KiralamaSistemi::aracEkle(std::unique_ptr<Arac> yeni) {
    if (aracBul(yeni->getPlaka()) != NULL) {
        // yeni, fonksiyondan cikarken unique_ptr tarafindan otomatik silinir (sizinti olmaz)
        throw GecersizGirdiHatasi("Bu plaka zaten kayitli: " + yeni->getPlaka());
    }
    araclar.push_back(yeni.release());
}

void KiralamaSistemi::aracSil(const std::string& plaka) {
    for (std::size_t i = 0; i < araclar.size(); ++i) {
        if (araclar[i]->getPlaka() == plaka) {
            if (!araclar[i]->getMusait()) {
                throw AracMusaitDegilHatasi("Kirada olan arac silinemez: " + plaka);
            }
            delete araclar[i];
            araclar.erase(araclar.begin() + i);
            return;
        }
    }
    throw AracBulunamadiHatasi("Arac bulunamadi: " + plaka);
}

std::vector<const Arac*> KiralamaSistemi::aracAra(const std::string& anahtar) const {
    std::vector<const Arac*> sonuc;
    std::string aranan = kucukHarf(anahtar);
    for (std::size_t i = 0; i < araclar.size(); ++i) {
        std::string metin = kucukHarf(araclar[i]->getPlaka() + " " + araclar[i]->getMarka()
                                      + " " + araclar[i]->tur());
        if (metin.find(aranan) != std::string::npos) {
            sonuc.push_back(araclar[i]);
        }
    }
    return sonuc;
}

void KiralamaSistemi::araclariListele(std::ostream& os) const {
    if (araclar.empty()) {
        os << "Kayitli arac yok.\n";
        return;
    }
    for (std::size_t i = 0; i < araclar.size(); ++i) {
        os << *araclar[i] << "\n";      // operator<< -> sanal yazdir()
    }
}

// ---------------------------------------------------------------------------
// Musteri islemleri
// ---------------------------------------------------------------------------
int KiralamaSistemi::musteriIndeks(int id) const {
    for (std::size_t i = 0; i < musteriler.size(); ++i) {
        if (musteriler[i].getId() == id) return static_cast<int>(i);
    }
    return -1;
}

int KiralamaSistemi::musteriEkle(const std::string& ad, const std::string& telefon) {
    int id = sonrakiMusteriId++;
    musteriler.push_back(Musteri(id, ad.c_str(), telefon));
    return id;
}

void KiralamaSistemi::musteriSil(int id) {
    int idx = musteriIndeks(id);
    if (idx < 0) {
        throw MusteriBulunamadiHatasi("Musteri bulunamadi: No " + std::to_string(id));
    }
    for (std::size_t i = 0; i < kiralamalar.size(); ++i) {
        if (kiralamalar[i].getAktif() && kiralamalar[i].getMusteri().getId() == id) {
            throw AracMusaitDegilHatasi("Aktif kiralamasi olan musteri silinemez.");
        }
    }
    musteriler.erase(musteriler.begin() + idx);
}

void KiralamaSistemi::musterileriListele(std::ostream& os) const {
    if (musteriler.empty()) {
        os << "Kayitli musteri yok.\n";
        return;
    }
    for (std::size_t i = 0; i < musteriler.size(); ++i) {
        os << musteriler[i] << "\n";
    }
}

// ---------------------------------------------------------------------------
// Kiralama islemleri
// ---------------------------------------------------------------------------
const Kiralama& KiralamaSistemi::kirala(int musteriId, const std::string& plaka, int gun) {
    if (gun <= 0) {
        throw GecersizGirdiHatasi("Gun sayisi sifirdan buyuk olmali.");
    }
    int idx = musteriIndeks(musteriId);
    if (idx < 0) {
        throw MusteriBulunamadiHatasi("Musteri bulunamadi: No " + std::to_string(musteriId));
    }
    Arac* arac = aracBul(plaka);
    if (arac == NULL) {
        throw AracBulunamadiHatasi("Arac bulunamadi: " + plaka);
    }
    if (!arac->getMusait()) {
        throw AracMusaitDegilHatasi("Arac su an kirada: " + plaka);
    }

    kiralamalar.push_back(Kiralama(sonrakiKiralamaId++, musteriler[idx], *arac, gun));
    arac->setMusait(false);
    return kiralamalar.back();
}

void KiralamaSistemi::iadeEt(int kiralamaId) {
    for (std::size_t i = 0; i < kiralamalar.size(); ++i) {
        if (kiralamalar[i].getId() == kiralamaId) {
            if (!kiralamalar[i].getAktif()) {
                throw GecersizGirdiHatasi("Bu kiralama zaten iade edilmis.");
            }
            kiralamalar[i].iadeEt();
            Arac* arac = aracBul(kiralamalar[i].getPlaka());
            if (arac != NULL) arac->setMusait(true);
            return;
        }
    }
    throw GecersizGirdiHatasi("Kiralama bulunamadi: #" + std::to_string(kiralamaId));
}

void KiralamaSistemi::kiralamalariListele(std::ostream& os) const {
    if (kiralamalar.empty()) {
        os << "Kayitli kiralama yok.\n";
        return;
    }
    for (std::size_t i = 0; i < kiralamalar.size(); ++i) {
        os << kiralamalar[i] << "\n";
    }
}

// ---------------------------------------------------------------------------
// Dosya islemleri
// ---------------------------------------------------------------------------
void KiralamaSistemi::dosyayaKaydet() const {
    std::ofstream arac(ARAC_DOSYASI);
    std::ofstream musteri(MUSTERI_DOSYASI);
    std::ofstream kiralama(KIRALAMA_DOSYASI);
    if (!arac || !musteri || !kiralama) {
        throw DosyaHatasi("Dosyalar yazma icin acilamadi (klasor izni var mi?).");
    }

    for (std::size_t i = 0; i < araclar.size(); ++i) {
        arac << araclar[i]->dosyaSatiri() << "\n";
    }
    for (std::size_t i = 0; i < musteriler.size(); ++i) {
        // Format: id|ad|telefon
        musteri << musteriler[i].getId() << '|' << musteriler[i].getAd() << '|'
                << musteriler[i].getTelefon() << "\n";
    }
    for (std::size_t i = 0; i < kiralamalar.size(); ++i) {
        kiralama << kiralamalar[i].dosyaSatiri() << "\n";
    }

    if (!arac || !musteri || !kiralama) {
        throw DosyaHatasi("Dosyaya yazarken hata olustu.");
    }
}

// Alan listesinden dogru Arac alt sinifini uretir (basit "fabrika")
Arac* KiralamaSistemi::aracOlustur(const std::vector<std::string>& a, int satirNo) {
    // a: tur|plaka|marka|gunlukUcret|musait|ozel alanlar...
    const std::string dosya = ARAC_DOSYASI;
    const std::string tur = a[0];
    double gunluk = ondalik(a[3], dosya, satirNo);
    Arac* yeni = NULL;

    if (tur == "Otomobil" && a.size() == 6) {
        yeni = new Otomobil(a[1], a[2], gunluk, tamSayi(a[5], dosya, satirNo));
    } else if (tur == "LuksOtomobil" && a.size() == 7) {
        yeni = new LuksOtomobil(a[1], a[2], gunluk, tamSayi(a[5], dosya, satirNo),
                                ondalik(a[6], dosya, satirNo));
    } else if (tur == "Minibus" && a.size() == 6) {
        yeni = new Minibus(a[1], a[2], gunluk, tamSayi(a[5], dosya, satirNo));
    } else if (tur == "Kamyonet" && a.size() == 6) {
        yeni = new Kamyonet(a[1], a[2], gunluk, ondalik(a[5], dosya, satirNo));
    } else {
        throw DosyaHatasi(dosya + " satir " + std::to_string(satirNo)
                          + ": bilinmeyen arac turu veya eksik alan: " + tur);
    }
    yeni->setMusait(a[4] == "1");
    return yeni;
}

void KiralamaSistemi::dosyadanOku() {
    aracleriTemizle();
    musteriler.clear();
    kiralamalar.clear();
    sonrakiMusteriId = 1;
    sonrakiKiralamaId = 1;

    std::string satir;
    int satirNo;

    // --- araclar ---
    std::ifstream arac(ARAC_DOSYASI);
    satirNo = 0;
    while (arac && std::getline(arac, satir)) {
        ++satirNo;
        if (satir.empty()) continue;
        std::vector<std::string> alan = bol(satir);
        if (alan.size() < 6) {
            throw DosyaHatasi(std::string(ARAC_DOSYASI) + " satir " + std::to_string(satirNo)
                              + ": eksik alan.");
        }
        araclar.push_back(aracOlustur(alan, satirNo));
    }

    // --- musteriler ---
    std::ifstream musteri(MUSTERI_DOSYASI);
    satirNo = 0;
    while (musteri && std::getline(musteri, satir)) {
        ++satirNo;
        if (satir.empty()) continue;
        std::vector<std::string> alan = bol(satir);
        if (alan.size() != 3) {
            throw DosyaHatasi(std::string(MUSTERI_DOSYASI) + " satir " + std::to_string(satirNo)
                              + ": alan sayisi hatali.");
        }
        int id = tamSayi(alan[0], MUSTERI_DOSYASI, satirNo);
        musteriler.push_back(Musteri(id, alan[1].c_str(), alan[2]));
        if (id >= sonrakiMusteriId) sonrakiMusteriId = id + 1;
    }

    // --- kiralamalar ---
    std::ifstream kiralama(KIRALAMA_DOSYASI);
    satirNo = 0;
    while (kiralama && std::getline(kiralama, satir)) {
        ++satirNo;
        if (satir.empty()) continue;
        std::vector<std::string> alan = bol(satir);
        if (alan.size() != 9) {
            throw DosyaHatasi(std::string(KIRALAMA_DOSYASI) + " satir " + std::to_string(satirNo)
                              + ": alan sayisi hatali.");
        }
        int id = tamSayi(alan[0], KIRALAMA_DOSYASI, satirNo);
        Musteri m(tamSayi(alan[1], KIRALAMA_DOSYASI, satirNo), alan[2].c_str(), alan[3]);
        kiralamalar.push_back(Kiralama(id, m, alan[4], alan[5],
                                       tamSayi(alan[6], KIRALAMA_DOSYASI, satirNo),
                                       Ucret(ondalik(alan[7], KIRALAMA_DOSYASI, satirNo)),
                                       alan[8] == "1"));
        if (id >= sonrakiKiralamaId) sonrakiKiralamaId = id + 1;
    }
}
