#pragma once
#include <iostream>

class box{
protected:
    double length;
    double width;
    double height;
public:
    box(double len, double wid, double hei) :
        length(len), width(wid), height(hei){
    }

    virtual double volume() const;

    double surface() const;
    void addr() const;
    void print() const;
};

double box::volume() const{
    return length*width*height;
};

double box::surface() const{
    return 2 * (length * width + length * height + width * height);
};

void box::addr() const{
    std::cout << "Object address = " << this << std::endl;
    std::cout << "&length = " << &length << std::endl;
    std::cout << "&width = " << &width << std::endl;
    std::cout << "&height = " << &height << std::endl;
}
void box::print() const{
    std::cout << "length = " << length << std::endl;
    std::cout << "width = " << width << std::endl;
    std::cout << "height = " << height << std::endl;
}
