//
// Created by ucitel on 20.04.2023.
//

#ifndef DATUM_DATUM_H
#define DATUM_DATUM_H

#include <iostream>
#include <string>

const int MinRok = 1970;
const int MaxRok = 2100;


class datum {
public:
    datum();
    datum(int, int, int);
    datum(datum const &);
    virtual ~ datum();
    bool setDatum(int, int, int);
    int getDen() const;
    int getMesic() const;
    int getRok() const;
    int pocetDniOd1970(int, int, int) const;
    int pocetDniOd1970() const;
    int denVTydnu() const;
    std::string denVTydnu(int) const;
private:
    int dny1970;
    bool prestupnyRok(int) const;
    int pocetDniVMesici(int, int) const;
    bool kontrolaData(int, int, int) const;
    void systemoveDatum();
};

std::ostream &operator <<(std::ostream &, const datum &);

#endif //DATUM_DATUM_H
