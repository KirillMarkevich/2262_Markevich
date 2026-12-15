#pragma once
#include <iostream>

class contents {
protected:
    double price;
    double fragility;

public:
    contents(double p, double f) : price(p), fragility(f) {}

    virtual double delivery_price() const {
        return 100.0 + price * 0.02 + fragility * 50.0;
    }

    virtual void addr() const {
        std::cout << "contents subobject = " << this << std::endl;
        std::cout << "&price = " << &price << std::endl;
        std::cout << "&fragility = " << &fragility << std::endl;
    }

    virtual ~contents() = default;
};
