#include "Triangle.h"
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <sstream>

using namespace std;

static const double PI = 3.14159265358979323846;
static const double EPS = 1e-9;

void Triangle::validateSide(double value, const char* name)
{
    if (!isfinite(value) || value <= EPS)
    {
        cerr << "Error: side '" << name
            << "' must be a positive finite number (received: " << value << ")." << endl;
        exit(1);
    }
}

void Triangle::validateTriangleInequality(double x, double y, double z)
{
    if (x + y <= z + EPS || x + z <= y + EPS || y + z <= x + EPS)
    {
        cerr << "Error: sides (" << x << ", " << y << ", " << z
            << ") do not satisfy the triangle inequality." << endl;
        exit(1);
    }
}

void Triangle::setSidesDirect(double x, double y, double z)
{
    validateSide(x, "a");
    validateSide(y, "b");
    validateSide(z, "c");
    validateTriangleInequality(x, y, z);
    a = x;
    b = y;
    c = z;
}

Triangle::Triangle(double x, double y, double z)
    : a(1.0), b(1.0), c(1.0)
{
    setSidesDirect(x, y, z);
}

Triangle::Triangle(const Triangle& other)
    : a(other.a), b(other.b), c(other.c)
{
}

Triangle::~Triangle()
{
}

void Triangle::setA(double value)
{
    validateSide(value, "a");
    validateTriangleInequality(value, b, c);
    a = value;
}

void Triangle::setB(double value)
{
    validateSide(value, "b");
    validateTriangleInequality(a, value, c);
    b = value;
}

void Triangle::setC(double value)
{
    validateSide(value, "c");
    validateTriangleInequality(a, b, value);
    c = value;
}

void Triangle::changeSides(double newA, double newB, double newC)
{
    setSidesDirect(newA, newB, newC);
}

double Triangle::perimeter() const
{
    return a + b + c;
}

void Triangle::anglesDegrees(double& alpha, double& beta, double& gamma) const
{
    auto clampCos = [](double val) {
        if (val > 1.0) return 1.0;
        if (val < -1.0) return -1.0;
        return val;
        };

    double cosAlpha = clampCos((b * b + c * c - a * a) / (2.0 * b * c));
    double cosBeta = clampCos((a * a + c * c - b * b) / (2.0 * a * c));
    double cosGamma = clampCos((a * a + b * b - c * c) / (2.0 * a * b));

    alpha = acos(cosAlpha) * 180.0 / PI;
    beta = acos(cosBeta) * 180.0 / PI;
    gamma = acos(cosGamma) * 180.0 / PI;
}

Triangle::operator string() const
{
    double alpha = 0.0, beta = 0.0, gamma = 0.0;
    anglesDegrees(alpha, beta, gamma);

    ostringstream oss;
    oss << fixed << setprecision(2);
    oss << "Triangle(a=" << a << ", b=" << b << ", c=" << c
        << ", P=" << perimeter()
        << ", angles=[" << alpha << " deg, " << beta << " deg, " << gamma << " deg])";
    return oss.str();
}

ostream& operator<<(ostream& out, const Triangle& t)
{
    return out << static_cast<string>(t);
}

istream& operator>>(istream& in, Triangle& t)
{
    double x, y, z;
    cout << "Enter side a: ";
    if (!(in >> x))
    {
        cerr << "Error reading side a." << endl;
        exit(1);
    }
    cout << "Enter side b: ";
    if (!(in >> y))
    {
        cerr << "Error reading side b." << endl;
        exit(1);
    }
    cout << "Enter side c: ";
    if (!(in >> z))
    {
        cerr << "Error reading side c." << endl;
        exit(1);
    }
    t.changeSides(x, y, z);
    return in;
}