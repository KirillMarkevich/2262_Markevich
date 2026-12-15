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
    double volume();
    double surface();
    void addr();
    void print();
};

double box::volume(){
    return length*width*height;
};

double box::surface(){
    return 2 * (length * width + length * height + width * height);
};

void box::addr(){
    std::cout << "Object address = " << this << std::endl;
    std::cout << "&length = " << &length << std::endl;
    std::cout << "&width = " << &width << std::endl;
    std::cout << "&height = " << &height << std::endl;
}
void box::print(){
    std::cout << "length = " << length << std::endl;
    std::cout << "width = " << width << std::endl;
    std::cout << "height = " << height << std::endl;
}
