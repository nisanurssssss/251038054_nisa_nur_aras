#ifndef MUSTERI_H
#define MUSTERI_H

#include <iostream>
#include <string>

// ---------------------------------------------------------------------------
// Musteri: adini DINAMIK bellekte (char*) tutar. Bu yuzden Rule of Three
// uygulanir: kopya yapici + atama operatoru (derin kopya) + yikici.
// ---------------------------------------------------------------------------
class Musteri {
private:
    int id;
    char* ad;                // new[] ile ayrilan dinamik dizi
    std::string telefon;

    static char* kopyala(const char* kaynak);   // yardimci: yeni bellege kopya olusturur

public:
    Musteri(int id = 0, const char* ad = "", const std::string& telefon = "");
    Musteri(const Musteri& diger);               // kopya yapici (derin kopya)
    Musteri& operator=(const Musteri& diger);    // atama operatoru (derin kopya)
    ~Musteri();                                  // dinamik belleği serbest birakir

    int getId() const;
    const char* getAd() const;
    const std::string& getTelefon() const;

    bool operator==(const Musteri& diger) const; // ayni id ise ayni musteri

    friend std::ostream& operator<<(std::ostream& os, const Musteri& m);
};

#endif
