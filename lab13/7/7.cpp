#include <iostream>
#include "package.cpp"

int main() {
    package local(10, 8, 5, 1, 2000, 2);
    package* heap = new package(12, 9, 6, 1, 3500, 1);

    std::cout << "Stack object:" << std::endl;
    std::cout << "&local = " << &local << ", size = " << sizeof(local) << std::endl;
    local.addr();
    std::cout << "delivery price = " << local.delivery_price() << std::endl;

    std::cout << "Heap object:" << std::endl;
    std::cout << "heap = " << heap << ", size = " << sizeof(*heap) << std::endl;
    heap->addr();
    std::cout << "delivery price = " << heap->delivery_price() << std::endl;

    box* p_box = heap;
    extbox* p_extbox = heap;
    contents* p_contents = heap;

    std::cout << "box pointer = " << static_cast<void*>(p_box) << std::endl;
    std::cout << "extbox pointer = " << static_cast<void*>(p_extbox) << std::endl;
    std::cout << "contents pointer = " << static_cast<void*>(p_contents) << std::endl;

    delete heap;
    return 0;
}
