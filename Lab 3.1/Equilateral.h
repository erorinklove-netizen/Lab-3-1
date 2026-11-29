#pragma once
#include "Triangle.h"

class Equilateral : public Triangle
{
private:
    double area;

    void recalculateArea();

public:
    Equilateral(double side = 3.0);
    Equilateral(const Equilateral& other);
    ~Equilateral() override;

    double getArea() const { return area; }

    void setSide(double side);
    void setA(double value);
    void setB(double value);
    void setC(double value);
    void changeSides(double newA, double newB, double newC);

    double calcArea();

    operator string() const;

    friend ostream& operator<<(ostream& out, const Equilateral& eq);
    friend istream& operator>>(istream& in, Equilateral& eq);
};
