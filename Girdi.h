#ifndef GIRDI_H
#define GIRDI_H

// Kullanicidan guvenli girdi okuma yardimcilari.
// Hatali girdi programi cokertmez; GecersizGirdiHatasi firlatilir ve main() yakalar.

#include <algorithm>
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include "Hatalar.h"

// TEMPLATE fonksiyon: int, double vb. her sayisal tur icin calisir (odev: template / STL).
// Satirin tamami T turune cevrilemezse (ornegin "abc" ya da "5x") istisna firlatir.
template <typename T>
T girdiOku(const std::string& mesaj) {
    std::cout << mesaj;
    std::string satir;
    if (!std::getline(std::cin, satir)) {
        throw GirisKapandiHatasi();
    }
    std::istringstream iss(satir);
    T deger;
    char fazla;
    if (!(iss >> deger) || (iss >> fazla)) {
        throw GecersizGirdiHatasi("Gecersiz giris: '" + satir + "'");
    }
    return deger;
}

// Sifirdan buyuk bir sayi okur (gun sayisi, ucret, kapasite icin)
template <typename T>
T pozitifOku(const std::string& mesaj) {
    T deger = girdiOku<T>(mesaj);
    if (deger <= 0) {
        throw GecersizGirdiHatasi("Deger sifirdan buyuk olmali.");
    }
    return deger;
}

// Bos olmayan bir metin okur. Dosya ayiraci olarak '|' kullandigimiz icin onu yasaklariz.
inline std::string metinOku(const std::string& mesaj) {
    std::cout << mesaj;
    std::string satir;
    if (!std::getline(std::cin, satir)) {
        throw GirisKapandiHatasi();
    }
    // bastaki ve sondaki bosluklari at
    std::size_t bas = satir.find_first_not_of(" \t\r");
    std::size_t son = satir.find_last_not_of(" \t\r");
    if (bas == std::string::npos) {
        throw GecersizGirdiHatasi("Bos giris yapilamaz.");
    }
    satir = satir.substr(bas, son - bas + 1);
    if (satir.find('|') != std::string::npos) {
        throw GecersizGirdiHatasi("'|' karakteri kullanilamaz.");
    }
    return satir;
}

inline std::string buyukHarf(std::string s) {
    for (std::size_t i = 0; i < s.size(); ++i) {
        s[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(s[i])));
    }
    return s;
}

inline std::string kucukHarf(std::string s) {
    for (std::size_t i = 0; i < s.size(); ++i) {
        s[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(s[i])));
    }
    return s;
}

#endif
