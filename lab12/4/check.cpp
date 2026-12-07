#include <iostream>
#include "box.cpp"

int main() {
    static box b(10, 8, 5);

    box a(7, 6, 4);

    box *c = new box(15, 5, 3);

    std::cout << "Static:" << std::endl;
    b.addr();

    std::cout << "Stack:" << std::endl;
    a.addr();

    std::cout << "Heap:" << std::endl;
    c->addr();

    delete c;

    return 0;
}
