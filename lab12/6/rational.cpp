#include <iostream>
#include <stdexcept>

class rational {
private:
    long long nom;
    unsigned long long denom;

public:
    rational() : nom(0), denom(1) {}

    rational(long long n) : nom(n), denom(1) {}

    rational(long long n, unsigned long long d)
        : nom(n), denom(d) {
        if (d == 0) {
            throw std::invalid_argument("Denominator cannot be zero");
        }
    }

    void print() const {
        std::cout << nom << "/" << denom << std::endl;
    }
};

int main() {
    rational defaultValue;
    rational whole = 3;
    rational fraction(-2, 3);
    rational copy = fraction;

    defaultValue.print();
    whole.print();
    fraction.print();
    copy.print();

    return 0;
}
