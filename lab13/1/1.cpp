#include <iostream>
#include "box.cpp"

int main() {
    box a(10, 8, 5);
        a.print();
        a.addr();
        std::cout << "volume = " << a.volume() << std::endl;
        std::cout << "sizeof(box) = " << sizeof(a) << " bytes" << std::endl;

        return 0;
}
