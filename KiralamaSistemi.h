#ifndef KIRALAMASISTEMI_H
#define KIRALAMASISTEMI_H

#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include "Arac.h"
#include "Kiralama.h"
#include "Musteri.h"

// ---------------------------------------------------------------------------
// KiralamaSistemi: tum arac, musteri ve kiralama kayitlarini yoneten ana sinif.
//  - araclar     : vector<Arac*>  -> POLIMORFIK koleksiyon (Otomobil, Minibus... ayni listede)
//  - musteriler  : vector<Musteri>
//  - kiralamalar : vector<Kiralama>
// Araclarin sahibi bu sinifdir; yikicisi hepsini delete eder (sanal yikici sayesinde
// turemis siniflarin yikicilari da dogru calisir).
// ---------------------------------------------------------------------------
class KiralamaSistemi {
private:
    std::vector<Arac*> araclar;
    std::vector<Musteri> musteriler;
    std::vector<Kiralama> kiralamalar;
    int sonrakiMusteriId;
    int sonrakiKiralamaId;

    // Sistem nesnesi kopyalanamaz (ham isaretci sahipligi var)
    KiralamaSistemi(const KiralamaSistemi&);
    KiralamaSistemi& operator=(const KiralamaSistemi&);

    Arac* aracBul(const std::string& plaka) const;
    int musteriIndeks(int id) const;
    void aracleriTemizle();
    static Arac* aracOlustur(const std::vector<std::string>& alan, int satirNo);

public:
    KiralamaSistemi();
    ~KiralamaSistemi();

    // --- Arac islemleri ---
    void aracEkle(std::unique_ptr<Arac> yeni);          // sahipligi sisteme devreder
    void aracSil(const std::string& plaka);
    std::vector<const Arac*> aracAra(const std::string& anahtar) const;
    void araclariListele(std::ostream& os) const;

    // --- Musteri islemleri ---
    int musteriEkle(const std::string& ad, const std::string& telefon);
    void musteriSil(int id);
    void musterileriListele(std::ostream& os) const;

    // --- Kiralama islemleri ---
    const Kiralama& kirala(int musteriId, const std::string& plaka, int gun);
    void iadeEt(int kiralamaId);
    void kiralamalariListele(std::ostream& os) const;

    // --- Dosya islemleri (ofstream / ifstream) ---
    void dosyayaKaydet() const;
    void dosyadanOku();
};

#endif
