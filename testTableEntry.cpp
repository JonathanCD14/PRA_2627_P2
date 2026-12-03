#include <iostream>
#include "TableEntry.h"

int main() {
    TableEntry<int> e1("Catorze", 14), e2("Trenta-tres", 33), e3("Trenta-tres", 123);
    std::cout << "e1: " << e1 << "\ne2: " << e2 << "\ne3: " << e3 << "\n\n"
              << std::boolalpha
              << "e1 == e2 ? " << (e1 == e2) << "\ne1 != e2 ? " << (e1 != e2) << "\n\n"
              << "e1 == e3 ? " << (e1 == e3) << "\ne1 != e3 ? " << (e1 != e3) << "\n\n"
              << "e2 == e3 ? " << (e2 == e3) << "\ne2 != e3 ? " << (e2 != e3) << '\n';
}
