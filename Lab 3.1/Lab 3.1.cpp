#include "Equilateral.h"
#include <iostream>

using namespace std;

// Function taking and returning a base class object
Triangle processBaseTriangle(Triangle t)
{
    t.setA(t.getA() + 1.0);
    t.setB(t.getB() + 1.0);
    t.setC(t.getC() + 1.0);
    return t;
}

int main()
{
    cout << "=== 1. Keyboard input and object creation ===" << endl;
    Triangle tInput;
    cin >> tInput;

    Equilateral eqInput;
    cin >> eqInput;

    Triangle tDefault;
    Triangle tCopy(tInput);
    Triangle* tDyn = new Triangle(tInput.getA(), tInput.getB(), tInput.getC());

    Equilateral eqDefault;
    Equilateral eqCopy(eqInput);
    Equilateral* eqDyn = new Equilateral(eqInput.getA());

    cout << "\ntInput:    " << tInput << endl;
    cout << "tDefault:  " << tDefault << endl;
    cout << "tCopy:     " << tCopy << endl;
    cout << "tDyn:      " << *tDyn << endl;
    cout << "eqInput:   " << eqInput << endl;
    cout << "eqDefault: " << eqDefault << endl;
    cout << "eqCopy:    " << eqCopy << endl;
    cout << "eqDyn:     " << *eqDyn << endl;

    cout << "\n=== 2. Changing sides, angles, perimeter, and area ===" << endl;
    tDefault.changeSides(7.0, 24.0, 25.0);
    tDefault.setA(8.0);
    tDefault.setB(15.0);
    tDefault.setC(17.0);

    double a = 0, b = 0, g = 0;
    tDefault.anglesDegrees(a, b, g);
    cout << "Updated tDefault: " << static_cast<string>(tDefault) << endl;
    cout << "Perimeter of tDefault: " << tDefault.perimeter() << endl;

    eqInput.setSide(eqInput.getA() + 2.0);
    cout << "Updated eqInput (calcArea() = " << eqInput.calcArea()
        << ", getArea() = " << eqInput.getArea() << "): " << eqInput << endl;

    cout << "\n=== 3. Base class function and substitution principle ===" << endl;
    Triangle resFromBase = processBaseTriangle(tInput);
    cout << "Result of processBaseTriangle(tInput): " << resFromBase << endl;

    Triangle resFromDerived = processBaseTriangle(eqInput);
    cout << "Substitution principle processBaseTriangle(eqInput): " << resFromDerived << endl;

    Triangle* polyPtr = &eqInput;
    cout << "Base class pointer to derived object (perimeter): "
        << polyPtr->perimeter() << endl;

    cout << "\n=== 4. Arrays of objects ===" << endl;
    Triangle triArr[2] = { tInput, Triangle(5, 12, 13) };
    Equilateral eqArr[2] = { eqInput, Equilateral(4.5) };

    for (int i = 0; i < 2; ++i)
    {
        cout << "triArr[" << i << "]: " << triArr[i] << endl;
        cout << "eqArr[" << i << "]: " << eqArr[i] << endl;
    }

    Triangle** dynPtrArr = new Triangle * [2];
    dynPtrArr[0] = new Triangle(6, 6, 6);
    dynPtrArr[1] = new Equilateral(7.0);
    for (int i = 0; i < 2; ++i)
    {
        cout << "dynPtrArr[" << i << "]: " << *dynPtrArr[i] << endl;
        delete dynPtrArr[i];
    }
    delete[] dynPtrArr;

    delete tDyn;
    delete eqDyn;

    return 0;
}