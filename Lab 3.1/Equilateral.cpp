#include "Equilateral.h"
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <sstream>

using namespace std;

static const double SQRT3 = 1.73205080756887729352;

void Equilateral::recalculateArea()
{
    double s = getA();
    area = (SQRT3 / 4.0) * s * s;
}

Equilateral::Equilateral(double side)
    : Triangle(side, side, side), area(0.0)
{
    recalculateArea();
}

Equilateral::Equilateral(const Equilateral& other)
    : Triangle(other), area(other.area)
{
}

Equilateral::~Equilateral()
{
}

void Equilateral::setSide(double side)
{
    setSidesDirect(side, side, side);
    recalculateArea();
}

void Equilateral::setA(double value)
{
    setSide(value);
}

void Equilateral::setB(double value)
{
    setSide(value);
}

void Equilateral::setC(double value)
{
    setSide(value);
}

void Equilateral::changeSides(double newA, double newB, double newC)
{
    if (fabs(newA - newB) > 1e-9 || fabs(newA - newC) > 1e-9 || fabs(newB - newC) > 1e-9)
    {
        cerr << "Error: all sides of an equilateral triangle must be equal." << endl;
        exit(1);
    }
    setSide(newA);
}

double Equilateral::calcArea()
{
    recalculateArea();
    return area;
}

Equilateral::operator string() const
{
    ostringstream oss;
    oss << fixed << setprecision(2);
    oss << "Equilateral(side=" << getA()
        << ", P=" << perimeter()
        << ", area=" << area << ")";
    return oss.str();
}

ostream& operator<<(ostream& out, const Equilateral& eq)
{
    return out << static_cast<string>(eq);
}

istream& operator>>(istream& in, Equilateral& eq)
{
    double side;
    cout << "Enter side of equilateral triangle: ";
    if (!(in >> side))
    {
        cerr << "Error reading side." << endl;
        exit(1);
    }
    eq.setSide(side);
    return in;
}