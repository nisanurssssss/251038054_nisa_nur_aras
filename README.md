# Arac Kiralama Sistemi (NYP Donem Projesi)

Konsol tabanli C++11 uygulamasi. Veriler `araclar.txt`, `musteriler.txt`, `kiralamalar.txt`
dosyalarina yazilir ve program acilirken okunur (dosyalar yoksa bos baslar).

## Derleme ve calistirma

    g++ -std=c++11 -Wall -Wextra -o arac_kiralama *.cpp
    ./arac_kiralama            (Windows: arac_kiralama.exe)

Code::Blocks / Visual Studio: tum .h ve .cpp dosyalarini projeye ekleyin, C++11 acik olsun.
Ekran ciktilari Turkce karakter sorunu yasanmasin diye bilerek ASCII yazildi.

## Dosyalar ve odev bilesenleri

| Odev gereksinimi | Nerede |
|---|---|
| En az 3 somut sinif, private/public | `Otomobil`, `LuksOtomobil`, `Minibus`, `Kamyonet`, `Musteri`, `Kiralama`, `Ucret` |
| Ctor/dtor zinciri, this, const uye fonksiyon | `Arac.cpp` (ctor/dtor + `aracSayisi` sayaci), `getXxx() const` fonksiyonlari |
| operator= ve Rule of Three (dinamik bellek) | `Musteri.cpp` (`char* ad`, kopya ctor + operator= + dtor) |
| Operator asiri yukleme | `Ucret` (`+`, `*`, `==`, `<<`), `Musteri` (`==`, `<<`), `Kiralama`/`Arac` (`<<`) |
| Tek seviye + cok seviyeli/hiyerarsik kalitim | `Arac -> Otomobil/Minibus/Kamyonet` (hiyerarsik), `Arac -> Otomobil -> LuksOtomobil` (cok seviyeli) |
| Soyut sinif + polimorfizm | `Arac` (saf sanal `ucretHesapla`, `tur`, `ozellikler`, `ekAlanlar`); `vector<Arac*>` ve `Arac&` uzerinden cagri |
| Containership (has-a) | `Kiralama` icinde `Musteri` ve `Ucret` uyeleri; `KiralamaSistemi` icinde vector'ler |
| try/catch, en az 2 istisna | `Hatalar.h` (6 ozel istisna), `main.cpp` catch bloklari |
| Dosya islemleri | `KiralamaSistemi::dosyayaKaydet()` / `dosyadanOku()` |
| Sanal yikici | `virtual ~Arac()`; `KiralamaSistemi::aracleriTemizle()` `Arac*` uzerinden delete eder |
| Template / STL | `Girdi.h` (`girdiOku<T>`, `pozitifOku<T>`), `std::vector`, `std::unique_ptr` |

## Ucret kurallari

- Otomobil: gun x gunluk ucret, 7 gun ve uzeri %10 indirim
- LuksOtomobil: Otomobil ucreti + gun x gunluk sofor bedeli
- Minibus: gun x gunluk ucret + gun x (yolcu kapasitesi x 2 TL)
- Kamyonet: gun x gunluk ucret + gun x (kapasite kg / 100 x 5 TL)
