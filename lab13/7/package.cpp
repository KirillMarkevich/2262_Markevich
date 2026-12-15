#pragma once
#include "extbox.cpp"
#include "contents.cpp"

class package : public extbox, public contents {
public:
    package(double len, double wid, double hei, double thick,
            double p, double f)
        : extbox(len, wid, hei, thick), contents(p, f) {}

    double delivery_price() const override {
        return contents::delivery_price()
             + extbox::volume() * 0.5;
    }

    void addr() const override {
        std::cout << "package object = " << this << std::endl;
        extbox::addr();
        contents::addr();
    }
};
