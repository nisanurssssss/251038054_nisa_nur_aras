#ifndef UCRET_H
#define UCRET_H

#include <iostream>

// Ucret: bir para tutarini temsil eden kucuk sinif.
// Kiralama ucreti hesaplarken operator+, operator* ve operator== asiri yuklenir
// (odev: "kiralama ucreti hesaplamada operator asiri yukleme").
class Ucret {
private:
    double tutar;

public:
    explicit Ucret(double tutar = 0.0);

    double getTutar() const;               // const uye fonksiyon

    Ucret operator+(const Ucret& diger) const;   // iki ucreti topla
    Ucret operator*(int kat) const;              // gun sayisi ile carp
    bool operator==(const Ucret& diger) const;

    friend std::ostream& operator<<(std::ostream& os, const Ucret& u);
};

#endif
