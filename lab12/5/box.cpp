#include <iostream>

class box {
public:
    int value;

    box(int v) : value(v) {}
};

int main() {
    box first(10);
    box second(20);

    box* x = &first;
    box* y = &second;

    std::cout << "Before x = y:" << std::endl;
    std::cout << "x address: " << x << ", value: " << x->value << std::endl;
    std::cout << "y address: " << y << ", value: " << y->value << std::endl;

    x = y;

    std::cout << "\nAfter x = y:" << std::endl;
    std::cout << "x address: " << x << ", value: " << x->value << std::endl;
    std::cout << "y address: " << y << ", value: " << y->value << std::endl;

    box third(30);
    box fourth(40);

    x = &third;
    y = &fourth;

    std::cout << "\nBefore *x = *y:" << std::endl;
    std::cout << "x address: " << x << ", value: " << x->value << std::endl;
    std::cout << "y address: " << y << ", value: " << y->value << std::endl;

    *x = *y;

    std::cout << "\nAfter *x = *y:" << std::endl;
    std::cout << "x address: " << x << ", value: " << x->value << std::endl;
    std::cout << "y address: " << y << ", value: " << y->value << std::endl;

    return 0;
}
