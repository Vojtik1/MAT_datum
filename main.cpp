#include <iostream>
#include "datum.h"

int main() {
    datum d1;
    datum d2(1, 5, 2023);
    datum d3(d1);
    std::cout << d1 << std::endl;
    std::cout << d2 << std::endl;
    std::cout << d3 << std::endl;

    return 0;
}
