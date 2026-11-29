#pragma once
#include <iostream>
#include <string>

using namespace std;

class Triangle
{
private:
    double a, b, c;

    static void validateSide(double value, const char* name);
    static void validateTriangleInequality(double x, double y, double z);

protected:
    void setSidesDirect(double x, double y, double z);

public:
    Triangle(double x = 3.0, double y = 4.0, double z = 5.0);
    Triangle(const Triangle& other);
    virtual ~Triangle();

    double getA() const { return a; }
    double getB() const { return b; }
    double getC() const { return c; }

    void setA(double value);
    void setB(double value);
    void setC(double value);
    void changeSides(double newA, double newB, double newC);

    double perimeter() const;
    void anglesDegrees(double& alpha, double& beta, double& gamma) const;

    operator string() const;

    friend ostream& operator<<(ostream& out, const Triangle& t);
    friend istream& operator>>(istream& in, Triangle& t);
};