#include <iostream>
#include <string>
#include "parser.h"

using namespace std;

Matrix m;
int passed = 0;
int failed = 0;

void check(string name, bool condition) {
    if (condition) {
        passed++;
    } else {
        failed++;
        cout << "FAIL: " << name << endl;
    }
}

bool sameDouble(double first, double second) {
    double difference = first - second;
    if (difference < 0)
        difference = -difference;
    return difference < 0.000000001;
}

void testValid(string line, int rows, int cols) {
    bool ok = parseMatrix(line, m);
    check(line, ok && m.rows == rows && m.cols == cols);
}

void testInvalid(string line) {
    check(line, !parseMatrix(line, m));
}

void testValue(string token, double re, double im) {
    Complex c;
    bool ok = parseComplex(token, c);
    check(token, ok && sameDouble(c.real(), re) && sameDouble(c.imag(), im));
}

void testMatrixValue(string line, int row, int col, double re, double im) {
    Matrix parsed;
    bool ok = parseMatrix(line, parsed);
    bool inRange = ok && row >= 0 && row < parsed.rows && col >= 0 && col < parsed.cols;
    check("matrix value " + line, inRange && sameDouble(parsed.data[row][col].real(), re) && sameDouble(parsed.data[row][col].imag(), im));
}

void testTrim(string input, string expected) {
    check("trim", trim(input) == expected);
}

void testPower(string input, int expected) {
    int power = 0;
    bool ok = parsePower(input, power);
    check("parsePower " + input, ok && power == expected);
}

void testInvalidPower(string input) {
    int power = 0;
    check("invalid parsePower " + input, !parsePower(input, power));
}

string repeated(string item, string sep, int n) {
    string s = item;
    for (int i = 1; i < n; i++)
        s += sep + item;
    return s;
}

int main() {
    testTrim("  hello\t\r\n", "hello");
    testTrim(" \t\r\n", "");
    testTrim("plain", "plain");

    testPower("0", 0);
    testPower("  +12 \t", 12);
    testPower("-3", -3);
    testPower("2147483647", 2147483647);
    testPower("-2147483648", -2147483647 - 1);
    testInvalidPower("");
    testInvalidPower("   ");
    testInvalidPower("2.5");
    testInvalidPower("3x");
    testInvalidPower("--2");
    testInvalidPower("999999999999999999999999999999");

    testValid("[1 2; 3 4]", 2, 2);
    testValid("[1, 2, 3; 4, 5, 6]", 2, 3);
    testValid("  [ 5 ]  \r", 1, 1);
    testValid("[3+4i 3-4i; i -i]", 2, 2);
    testValid("[1e-5+2i +i 4i]", 1, 3);
    testValid("[" + repeated("1", " ", 100) + "]", 1, 100);
    testValid("[" + repeated("1", ";", 100) + "]", 100, 1);

    testMatrixValue("[1 2; 3 4]", 0, 0, 1, 0);
    testMatrixValue("[1 2; 3 4]", 0, 1, 2, 0);
    testMatrixValue("[1 2; 3 4]", 1, 0, 3, 0);
    testMatrixValue("[1 2; 3 4]", 1, 1, 4, 0);
    testMatrixValue("[3+4i -2i]", 0, 0, 3, 4);
    testMatrixValue("[3+4i -2i]", 0, 1, 0, -2);

    testValue("3", 3, 0);
    testValue("-2.5", -2.5, 0);
    testValue("4i", 0, 4);
    testValue("i", 0, 1);
    testValue("-i", 0, -1);
    testValue("+i", 0, 1);
    testValue("3+4i", 3, 4);
    testValue("3-4i", 3, -4);
    testValue("3+i", 3, 1);
    testValue("1e-5+2i", 1e-5, 2);
    testValue("2e+3i", 0, 2000);
    testValue("-1.5e2-2.5e-1i", -150, -0.25);

    testInvalid("");
    testInvalid("[]");
    testInvalid("[1 2; 3]");
    testInvalid("[1 a; 3 4]");
    testInvalid("[1 2; 3 4");
    testInvalid("1 2; 3 4]");
    testInvalid("[1 2;; 3 4]");
    testInvalid("[1 2; 3 4;]");
    testInvalid("[2.5abc]");
    testInvalid("[1,,2]");
    testInvalid("[1 2,]");
    testInvalid("[[1 2]]");
    testInvalid("[1 2] x");
    testInvalid("[3++4i]");
    testInvalid("[3+4]");
    testInvalid("[4ii]");
    testInvalid("[inf]");
    testInvalid("[nan]");
    testInvalid("[0x1A]");
    testInvalid("[1e999]");
    testInvalid("[" + repeated("1", " ", 101) + "]");
    testInvalid("[" + repeated("1", ";", 101) + "]");

    cout << "Passed: " << passed << "  Failed: " << failed << endl;
    return failed == 0 ? 0 : 1;
}
