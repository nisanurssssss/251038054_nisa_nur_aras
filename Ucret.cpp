#include "Ucret.h"
#include <cmath>
#include <iomanip>

Ucret::Ucret(double tutar) {
    this->tutar = tutar;
}

double Ucret::getTutar() const {
    return tutar;
}

Ucret Ucret::operator+(const Ucret& diger) const {
    return Ucret(tutar + diger.tutar);
}

Ucret Ucret::operator*(int kat) const {
    return Ucret(tutar * kat);
}

bool Ucret::operator==(const Ucret& diger) const {
    // Kayan noktali sayilari dogrudan karsilastirmak yerine kucuk bir tolerans kullaniyoruz
    return std::fabs(tutar - diger.tutar) < 0.005;
}

std::ostream& operator<<(std::ostream& os, const Ucret& u) {
    // Akisin ayarlarini bozmamak icin eski halini saklayip geri yukluyoruz
    std::ios_base::fmtflags eskiBayrak = os.flags();
    std::streamsize eskiHassasiyet = os.precision();
    os << std::fixed << std::setprecision(2) << u.tutar << " TL";
    os.flags(eskiBayrak);
    os.precision(eskiHassasiyet);
    return os;
}
