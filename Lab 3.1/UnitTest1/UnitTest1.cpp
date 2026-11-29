#include "pch.h"
#include "CppUnitTest.h"
#include "D:\education\ООП\Lab 3.1\Triangle.h"
#include "D:\education\ООП\Lab 3.1\Equilateral.h"
#include <cmath>
#include <string>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

// Дублюємо оголошення функції з основного файлу для тестування
Triangle processBaseTriangle(Triangle t)
{
    t.setA(t.getA() + 1.0);
    t.setB(t.getB() + 1.0);
    t.setC(t.getC() + 1.0);
    return t;
}

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:
        TEST_METHOD(TestTrianglePerimeterAndAngles)
        {
            Triangle t(3.0, 4.0, 5.0);
            Assert::AreEqual(12.0, t.perimeter(), 1e-6);

            double alpha = 0.0, beta = 0.0, gamma = 0.0;
            t.anglesDegrees(alpha, beta, gamma);

            Assert::AreEqual(36.8698976, alpha, 1e-4);
            Assert::AreEqual(53.1301024, beta, 1e-4);
            Assert::AreEqual(90.0, gamma, 1e-4);
        }

        TEST_METHOD(TestTriangleChangeSidesAndString)
        {
            Triangle t;
            t.changeSides(5.0, 12.0, 13.0);
            Assert::AreEqual(5.0, t.getA(), 1e-6);
            Assert::AreEqual(12.0, t.getB(), 1e-6);
            Assert::AreEqual(13.0, t.getC(), 1e-6);
            Assert::AreEqual(30.0, t.perimeter(), 1e-6);

            string s = static_cast<string>(t);
            Assert::IsTrue(s.find("Triangle(") != string::npos);
            Assert::IsTrue(s.find("P=30.00") != string::npos);
        }

        TEST_METHOD(TestEquilateralAreaAndUpdate)
        {
            Equilateral eq(4.0);
            double expectedArea = (sqrt(3.0) / 4.0) * 16.0;

            Assert::AreEqual(expectedArea, eq.getArea(), 1e-6);
            Assert::AreEqual(expectedArea, eq.calcArea(), 1e-6);
            Assert::AreEqual(12.0, eq.perimeter(), 1e-6);

            eq.setSide(6.0);
            double expectedUpdatedArea = (sqrt(3.0) / 4.0) * 36.0;
            Assert::AreEqual(expectedUpdatedArea, eq.getArea(), 1e-6);
            Assert::AreEqual(18.0, eq.perimeter(), 1e-6);
        }

        TEST_METHOD(TestSubstitutionWithBaseFunction)
        {
            Equilateral eq(3.0);
            Triangle res = processBaseTriangle(eq);

            Assert::AreEqual(4.0, res.getA(), 1e-6);
            Assert::AreEqual(4.0, res.getB(), 1e-6);
            Assert::AreEqual(4.0, res.getC(), 1e-6);
            Assert::AreEqual(12.0, res.perimeter(), 1e-6);
        }
    };
}