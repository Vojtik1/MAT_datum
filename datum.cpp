//
// Created by ucitel on 20.04.2023.
//

#include "datum.h"
#include <chrono>
#include <iostream>


bool datum::prestupnyRok(int r) const {
    return r % 4 == 0 && (r % 100 != 0 || r % 400 != 0);
}

int datum::pocetDniVMesici(int m, int r) const {
    int dny[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return prestupnyRok(r) && m == 2 ? 29 : dny[m - 1];
}

bool datum::kontrolaData(int d, int m, int r) const {
    if(r < MinRok || r > MaxRok){
        return false;
    }
    if(m < 1 || m > 12){
        return false;
    }
    if(d < 1 || d > pocetDniVMesici(m , r)){
        return false;
    }
    return true;
}

int datum::pocetDniOd1970(int d, int m, int r) const {
    int pocet = 0;
    for(int i = MinRok; i < r; i++){
        pocet += prestupnyRok(i) ? 366 : 365;
    }
    for(int i = 1; i < m; i++){
        pocet += pocetDniVMesici(i, r);
    }
    pocet += d;
    return pocet;
}

datum::datum() {
    systemoveDatum();
}

bool datum::setDatum(int d, int m, int y) {
    if(kontrolaData(d, m, y)){
        dny1970 = pocetDniOd1970(d, m, y);
        return true;
    }
    return false;
}

int datum::getDen() const {
    int pocet = dny1970;
    int rok = MinRok;
    int mesic = 1;
    int dny = prestupnyRok(rok) ? 366 : 365;
    while(pocet > dny){
        pocet -= dny;
        rok ++;
        dny = prestupnyRok(rok) ? 366 : 365;
    }
    while(pocet > pocetDniVMesici(mesic, rok)){
        pocet -= pocetDniVMesici(mesic, rok);
        mesic ++;
    }
    return pocet;
}

int datum::getMesic() const {
    int pocet = dny1970;
    int rok = MinRok;
    int mesic = 1;
    int dny = prestupnyRok(rok) ? 366 : 365;
    while(pocet > dny){
        pocet -= dny;
        rok ++;
        dny = prestupnyRok(rok) ? 366 : 365;
    }
    while(pocet > pocetDniVMesici(mesic, rok)){
        pocet -= pocetDniVMesici(mesic, rok);
        mesic ++;
    }
    return mesic;
}

int datum::getRok() const {
    int pocet = dny1970;
    int rok = MinRok;
    int dny = prestupnyRok(rok) ? 366 : 365;
    while(pocet > dny){
        pocet -= dny;
        rok ++;
        dny = prestupnyRok(rok) ? 366 : 365;
    }
    return rok;
}

datum::~datum() {
}

datum::datum(int d, int m, int r) {
    if (!setDatum(d, m, r)){
        systemoveDatum();
    }
}

void datum::systemoveDatum() {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm tm = *std::localtime(&t);
    int year = tm.tm_year + 1900; // roky od 1900
    int month = tm.tm_mon + 1; // měsíce od 0 (leden) do 11 (prosinec)
    int day = tm.tm_mday; // den v měsíci (1-31)
    dny1970 = pocetDniOd1970(day, month, year);
}

datum::datum(const datum &orig) {
    setDatum(orig.getDen(), orig.getMesic(), orig.getRok());
}



int datum::denVTydnu() const {
    return (dny1970 + 4) % 7 == 0 ? 7 : (dny1970 + 4) % 7;
}

std::string datum::denVTydnu(int den) const {
    switch (den) {
        case 1:
            return "pondeli";
        case 2:
            return "utery";
        case 3:
            return "streda";
        case 4:
            return "ctvrtek";
        case 5:
            return "patek";
        case 6:
            return "sobota";
        case 7:
            return "nedele";
    }
}

int datum::pocetDniOd1970() const {
    return dny1970;
}

std::ostream &operator<<(std::ostream &os, const datum &d) {
    os << d.getDen() << ". " << d.getMesic() << ". " << d.getRok();
    os << ",     den v tydnu " << d.denVTydnu(d.denVTydnu());
    os << ",     pocet dni od roku 1970 = " << d.pocetDniOd1970();
    return os;
}
