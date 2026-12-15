#pragma once
#include <iostream>
#include "box.cpp"

class extbox : public box{
private:
    double thickness;
public:
    extbox(double len, double wid, double hei, double thick) :
        box(len, wid, hei), thickness(thick){
    }
    double volume() const override;
    void addr() const override;
    void print() const override;
};

double extbox::volume() const{
    return (length - 2*thickness) * (width - 2*thickness) * (height - 2*thickness);
};

void extbox::addr() const{
    box::addr();
    std::cout << "&thick = " << &thickness << std::endl;
}

void extbox::print() const{
    box::print();
    std::cout << "thick = " << thickness << std::endl;
}
