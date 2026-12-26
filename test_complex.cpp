#include <iostream>
#include "Complex.h"
#include "Output.h"

using namespace std;

int passed = 0;
int failed = 0;

void check(string name, bool condition) {
    if (condition)
        passed++;
    else {
        failed++;
        cout << "FAIL: " << name << endl;
    }
}

void testComplex(string name, const Complex &value, string expected) {
    check(name, value.toString() == expected);
}

int main() {
    testComplex("real", Complex(3, 0), "3");
    testComplex("imaginary unit", Complex(0, 1), "i");
    testComplex("negative imaginary unit", Complex(0, -1), "-i");
    testComplex("complex value", Complex(1, 2), "1+2i");
    testComplex("negative imaginary", Complex(1, -2), "1-2i");
    testComplex("zero real and imaginary", Complex(0, 0), "0");

    check("format rounds four decimals", formatNumber(0.065789f) == "0.0658");
    check("format trims zeros", formatNumber(15.2f) == "15.2");
    check("format removes negative zero", formatNumber(-0.00001f) == "0");

    Complex sum = Complex(1, 2) + Complex(3, -5);
    testComplex("addition", sum, "4-3i");
    Complex product = Complex(1, 2) * Complex(3, 4);
    testComplex("multiplication", product, "-5+10i");
    Complex quotient = Complex(1, 2) / Complex(3, 4);
    testComplex("division", quotient, "0.44+0.08i");

    cout << "Passed: " << passed << "  Failed: " << failed << endl;
    return failed == 0 ? 0 : 1;
}
