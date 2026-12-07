// ---------------------------------------------------------------------------
// NYP Donem Projesi - Arac Kiralama Sistemi
// Konsol menusu: ekle / listele / sil / ara / kirala / iade / kaydet-cik
// Veriler program kapanirken araclar.txt, musteriler.txt, kiralamalar.txt
// dosyalarina yazilir ve program acilirken oradan okunur.
// ---------------------------------------------------------------------------
#include <iostream>
#include <memory>
#include <string>
#include "Girdi.h"
#include "Hatalar.h"
#include "KiralamaSistemi.h"

using namespace std;

// Kullanicidan arac turunu ve ozel alanlarini alip uygun nesneyi uretir.
// Donus tipi taban sinif isaretcisidir: hangi tur olursa olsun Arac olarak tasinir.
static unique_ptr<Arac> aracOlusturEtkilesimli() {
    cout << "Arac turu: 1) Otomobil  2) Luks Otomobil  3) Minibus  4) Kamyonet\n";
    int tur = girdiOku<int>("Secim: ");
    if (tur < 1 || tur > 4) {
        throw GecersizGirdiHatasi("Arac turu 1-4 arasinda olmali.");
    }

    string plaka = buyukHarf(metinOku("Plaka: "));
    string marka = metinOku("Marka/Model: ");
    double gunluk = pozitifOku<double>("Gunluk ucret (TL): ");

    switch (tur) {
        case 1: {
            int koltuk = pozitifOku<int>("Koltuk sayisi: ");
            return unique_ptr<Arac>(new Otomobil(plaka, marka, gunluk, koltuk));
        }
        case 2: {
            int koltuk = pozitifOku<int>("Koltuk sayisi: ");
            double sofor = pozitifOku<double>("Gunluk sofor ucreti (TL): ");
            return unique_ptr<Arac>(new LuksOtomobil(plaka, marka, gunluk, koltuk, sofor));
        }
        case 3: {
            int yolcu = pozitifOku<int>("Yolcu kapasitesi: ");
            return unique_ptr<Arac>(new Minibus(plaka, marka, gunluk, yolcu));
        }
        default: {
            double kg = pozitifOku<double>("Yuk kapasitesi (kg): ");
            return unique_ptr<Arac>(new Kamyonet(plaka, marka, gunluk, kg));
        }
    }
}

static void menuYazdir() {
    cout << "\n========== ARAC KIRALAMA SISTEMI ==========\n"
         << " 1) Arac ekle\n"
         << " 2) Araclari listele\n"
         << " 3) Arac sil\n"
         << " 4) Arac ara\n"
         << " 5) Musteri ekle\n"
         << " 6) Musterileri listele\n"
         << " 7) Musteri sil\n"
         << " 8) Arac kirala\n"
         << " 9) Arac iade al\n"
         << "10) Kiralamalari listele\n"
         << " 0) Kaydet ve cik\n"
         << "===========================================\n";
}

int main() {
    KiralamaSistemi sistem;

    // Baslangicta dosyalardan oku. Dosya bozuksa uzerine yazip veriyi kaybetmemek icin cik.
    try {
        sistem.dosyadanOku();
        cout << "Kayitlar dosyadan yuklendi. (Arac sayisi: " << Arac::getAracSayisi() << ")\n";
    } catch (const DosyaHatasi& e) {
        cerr << "Dosya okuma hatasi: " << e.what() << "\n"
             << "Veri kaybini onlemek icin program kapatiliyor. Dosyayi duzeltip tekrar deneyin.\n";
        return 1;
    }

    bool devam = true;
    while (devam) {
        menuYazdir();
        try {
            int secim = girdiOku<int>("Seciminiz: ");

            switch (secim) {
                case 1:
                    sistem.aracEkle(aracOlusturEtkilesimli());
                    cout << "Arac eklendi.\n";
                    break;
                case 2:
                    sistem.araclariListele(cout);
                    break;
                case 3: {
                    string plaka = buyukHarf(metinOku("Silinecek plaka: "));
                    sistem.aracSil(plaka);
                    cout << "Arac silindi.\n";
                    break;
                }
                case 4: {
                    string anahtar = metinOku("Aranacak (plaka / marka / tur): ");
                    vector<const Arac*> sonuc = sistem.aracAra(anahtar);
                    if (sonuc.empty()) {
                        cout << "Sonuc bulunamadi.\n";
                    }
                    for (size_t i = 0; i < sonuc.size(); ++i) {
                        cout << *sonuc[i] << "\n";
                    }
                    break;
                }
                case 5: {
                    string ad = metinOku("Ad Soyad: ");
                    string tel = metinOku("Telefon: ");
                    int id = sistem.musteriEkle(ad, tel);
                    cout << "Musteri eklendi. Musteri No: " << id << "\n";
                    break;
                }
                case 6:
                    sistem.musterileriListele(cout);
                    break;
                case 7: {
                    int id = girdiOku<int>("Silinecek musteri no: ");
                    sistem.musteriSil(id);
                    cout << "Musteri silindi.\n";
                    break;
                }
                case 8: {
                    int musteriNo = girdiOku<int>("Musteri no: ");
                    string plaka = buyukHarf(metinOku("Arac plakasi: "));
                    int gun = pozitifOku<int>("Kac gun: ");
                    const Kiralama& k = sistem.kirala(musteriNo, plaka, gun);
                    cout << "Kiralama olusturuldu:\n  " << k << "\n";
                    break;
                }
                case 9: {
                    int no = girdiOku<int>("Iade edilecek kiralama no: ");
                    sistem.iadeEt(no);
                    cout << "Arac iade alindi.\n";
                    break;
                }
                case 10:
                    sistem.kiralamalariListele(cout);
                    break;
                case 0:
                    devam = false;
                    break;
                default:
                    cout << "Gecersiz secim, 0-10 arasi bir sayi girin.\n";
            }
        } catch (const GirisKapandiHatasi&) {
            cout << "\nGirdi akisi kapandi, cikis yapiliyor.\n";
            devam = false;
        } catch (const KiralamaHatasi& e) {
            // Projeye ozel butun hatalar burada yakalanir; program calismaya devam eder
            cout << "HATA: " << e.what() << "\n";
        } catch (const exception& e) {
            cout << "Beklenmeyen hata: " << e.what() << "\n";
        }
    }

    try {
        sistem.dosyayaKaydet();
        cout << "Kayitlar dosyaya yazildi. Gule gule!\n";
    } catch (const DosyaHatasi& e) {
        cerr << "Kaydetme hatasi: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
