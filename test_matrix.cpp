// Tests for the matrix project.
// This file includes main.cpp directly, so you do not change anything in your code.
//
// Visual Studio:
//   1) Put this file in the project next to main.cpp
//      (if your file has another name, change the #include line below)
//   2) Right-click main.cpp > Properties > Excluded From Build = Yes
//   3) Run with Ctrl+F5
//   To run your program normally again, undo step 2 and exclude this file instead.

#include <iostream>
#include <sstream>
#include <string>
#include <cmath>
#include <exception>

// your main() becomes app_main(), so this file can have its own main()
#define main app_main
#include "main.cpp"
#undef main
// Compatibility wrappers for the test file's original helper names.
string complex_to_string(float realPart, float imaginaryPart) {
    return Complex(realPart, imaginaryPart).toString();
}

void parse_complex(const string& text, float& realPart, float& imaginaryPart) {
    Complex value;
    if (parseComplex(text, value)) {
        realPart = value.real();
        imaginaryPart = value.imag();
    } else {
        realPart = 0;
        imaginaryPart = 0;
    }
}

int passed = 0;
int failed = 0;

// ---------------- helpers ----------------

// keeps a failure message on one short line
string shorten(string s) {
    for (size_t i = 0; i < s.length(); i++)
        if (s[i] == '\n') s[i] = '|';
    if (s.length() > 90) s = s.substr(0, 90) + "...";
    return s;
}

void check(const string &name, const string &expected, const string &actual) {
    if (expected == actual) {
        passed++;
        return;
    }
    failed++;
    cout << "FAIL: " << name << endl;
    cout << "      expected: " << expected << endl;
    cout << "      got:      " << shorten(actual) << endl;
}

// runs your whole program: "text" is what the user types, the result is what it prints
string runProgram(const string &text) {
    istringstream in(text + "\n");
    ostringstream out;
    streambuf *oldIn = cin.rdbuf(in.rdbuf());
    streambuf *oldOut = cout.rdbuf(out.rdbuf());
    try {
        app_main();
    }
    catch (const exception &) {
        out << "CRASH (exception)";
    }
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);

    string result = out.str();
    while (!result.empty() && (result.back() == '\n' || result.back() == ' '))
        result.pop_back();
    return result;
}

// normalizes row separators and removes spaces before ']' so spacing does not affect operation tests
// (the exact spacing has its own test at the end)
string tidy(const string &s) {
    string result;
    for (size_t i = 0; i < s.length(); i++) {
        char c = s[i];
        if (c == ';' || c == ']')
            while (!result.empty() && result.back() == ' ') result.pop_back();
        result += c;
        if (c == ';') {
            while (i + 1 < s.length() && s[i + 1] == ' ') i++;
            result += ' ';
        }
    }
    return result;
}

void expectOutput(const string &name, const string &input, const string &expected) {
    check(name, expected, tidy(runProgram(input)));
}

// the input is wrong: the program must print a message and no matrix
void expectError(const string &name, const string &input) {
    string out = runProgram(input);
    bool message = out.find("Error") != string::npos || out.find("ERROR") != string::npos || out.find("singular") != string::npos;
    bool matrix = out.find('[') != string::npos;
    check(name, "Error", (message && !matrix) ? "Error" : out);
}

void testToString(float r, float im, const string &expected) {
    check("complex_to_string -> " + expected, expected, complex_to_string(r, im));
}

void testParse(const string &text, float r, float im) {
    float gotR = 0, gotIm = 0;
    parse_complex(text, gotR, gotIm);
    check("parse_complex \"" + text + "\"", complex_to_string(r, im), complex_to_string(gotR, gotIm));
}

// ---------------- tests ----------------

void testComplexText() {
    testToString(3, 0, "3");
    testToString(-3, 0, "-3");
    testToString(0, 0, "0");
    testToString(0, 1, "i");
    testToString(0, -1, "-i");
    testToString(0, 2.5f, "2.5i");
    testToString(1, 2, "1+2i");
    testToString(1, -2, "1-2i");
    testToString(1, 0.00001f, "1");
    testToString(1, -0.00001f, "1");
    testToString(0, -0.00001f, "0");
    testToString(2, 1, "2+i");
    testToString(2, -1, "2-i");
    testToString(-1, -2, "-1-2i");

    testParse("5", 5, 0);
    testParse("-5", -5, 0);
    testParse("2.5", 2.5f, 0);
    testParse("i", 0, 1);
    testParse("-i", 0, -1);
    testParse("+i", 0, 1);
    testParse("3i", 0, 3);
    testParse("-2.5i", 0, -2.5f);
    testParse("1+2i", 1, 2);
    testParse("1-2i", 1, -2);
    testParse("-1-2i", -1, -2);
    testParse("3+i", 3, 1);
    testParse("3-i", 3, -1);
    testParse("1.5+0.5i", 1.5f, 0.5f);
}

void testAddSubtract() {
    expectOutput("add 2x2", "[1 2; 3 4]\n+\n[5 6; 7 8]", "[6 8; 10 12]");
    expectOutput("add complex", "[1+2i]\n+\n[3-5i]", "[4-3i]");
    expectOutput("add non-square 2x3", "[1 2 3; 4 5 6]\n+\n[1 1 1; 2 2 2]", "[2 3 4; 6 7 8]");
    expectOutput("add negative decimals", "[-1.5 2.5i]\n+\n[0.5 -i]", "[-1 1.5i]");
    expectOutput("subtract 2x2", "[1 2; 3 4]\n-\n[5 6; 7 8]", "[-4 -4; -4 -4]");
    expectOutput("subtract to zero", "[1+i -2i]\n-\n[1+i -2i]", "[0 0]");
    expectError("add different rows", "[1 2; 3 4]\n+\n[1 2]");
    expectError("add different columns", "[1 2]\n+\n[1]");
    expectError("subtract different size", "[1; 2]\n-\n[1 2]");
}

void testMultiply() {
    expectOutput("multiply 2x2", "[1 2; 3 4]\n*\n[5 6; 7 8]", "[19 22; 43 50]");
    expectOutput("multiply complex 1x1", "[1+2i]\n*\n[3+4i]", "[-5+10i]");
    expectOutput("multiply complex 2x2", "[1+i 2; 0 i]\n*\n[i 1; 1 -i]", "[1+i 1-i; i 1]");
    expectOutput("multiply by identity", "[1 2; 3 4]\n*\n[1 0; 0 1]", "[1 2; 3 4]");
    expectOutput("multiply 2x3 by 3x2", "[1 2 3; 4 5 6]\n*\n[7 8; 9 10; 11 12]", "[58 64; 139 154]");
    expectOutput("multiply 1x3 by 3x1", "[1 2 3]\n*\n[4; 5; 6]", "[32]");
    expectOutput("multiply 2x1 by 1x2", "[1; 2]\n*\n[3 4]", "[3 4; 6 8]");
    expectError("multiply 2x3 by 2x3", "[1 2 3; 4 5 6]\n*\n[1 2 3; 4 5 6]");
    expectError("multiply 1x2 by 1x2", "[1 2]\n*\n[3 4]");
}

void testDivide() {
    expectOutput("divide 2x2", "[1 2; 3 4]\n/\n[2 0; 0 4]", "[0.5 0.5; 1.5 1]");
    expectOutput("divide complex 1x1", "[1+2i]\n/\n[3+4i]", "[0.44+0.08i]");
    expectOutput("divide 3x3 by itself", "[1 1 1; 0 2 5; 2 5 -1]\n/\n[1 1 1; 0 2 5; 2 5 -1]",
                 "[1 0 0; 0 1 0; 0 0 1]");
    expectOutput("divide 1x2 by 2x2", "[2 4]\n/\n[2 0; 0 4]", "[1 1]");
    expectError("divide by zero", "[1]\n/\n[0]");
    expectError("divide by singular matrix", "[1 2; 3 4]\n/\n[1 2; 2 4]");
    expectError("divide by non-square", "[1 2]\n/\n[3 4]");
}

void testPower() {
    expectOutput("power 0 is identity", "[1 2; 3 4]\n^\n0", "[1 0; 0 1]");
    expectOutput("power 1", "[1 2; 3 4]\n^\n1", "[1 2; 3 4]");
    expectOutput("power 2", "[1 2; 3 4]\n^\n2", "[7 10; 15 22]");
    expectOutput("power 3", "[1 2; 3 4]\n^\n3", "[37 54; 81 118]");
    expectOutput("i squared", "[i]\n^\n2", "[-1]");
    expectOutput("(1+i) to the 4", "[1+i]\n^\n4", "[-4]");
    expectError("power of non-square", "[1 2 3; 4 5 6]\n^\n2");

    // a negative power must not silently give the identity
    string out = tidy(runProgram("[1 2; 3 4]\n^\n-1"));
    bool ok = out == "[-2 1; 1.5 -0.5]" || out.find("Error") != string::npos || out.find("ERROR") != string::npos;
    check("power -1", "[-2 1; 1.5 -0.5] or Error", ok ? "[-2 1; 1.5 -0.5] or Error" : out);
}

void testTranspose() {
    expectOutput("transpose 2x2", "[1 2; 3 4]\nT", "[1 3; 2 4]");
    expectOutput("transpose 2x3", "[1 2 3; 4 5 6]\nT", "[1 4; 2 5; 3 6]");
    expectOutput("transpose row vector", "[1 2 3]\nT", "[1; 2; 3]");
    // plain transpose: the signs of i do not change
    expectOutput("transpose complex", "[1+i 2i; 3 4-i]\nT", "[1+i 3; 2i 4-i]");
}

void testDeterminant() {
    expectOutput("det 1x1", "[5]\nD", "5");
    expectOutput("det 2x2", "[1 2; 3 4]\nD", "-2");
    expectOutput("det complex 2x2", "[1+i 2; 3 1-i]\nD", "-4");
    expectOutput("det 3x3", "[2 0 1; 1 3 2; 1 1 4]\nD", "18");
    expectOutput("det complex 3x3", "[i 0 0; 0 i 0; 0 0 i]\nD", "-i");
    expectOutput("det 4x4", "[1 0 2 -1; 3 0 0 5; 2 1 4 -3; 1 0 5 0]\nD", "30");
    expectOutput("det 6x6", "[1 1 1 1 1 1; 0 2 1 1 1 1; 0 0 1 1 1 1; 0 0 0 2 1 1; 0 0 0 0 1 1; 0 0 0 0 0 2]\nD", "8");
    expectOutput("det singular is 0", "[1 2 3; 4 5 6; 7 8 9]\nD", "0");
    expectError("det of non-square", "[1 2 3; 4 5 6]\nD");
}

void testInverse() {
    expectOutput("inverse 1x1", "[4]\nI", "[0.25]");
    expectOutput("inverse 2x2", "[1 2; 3 4]\nI", "[-2 1; 1.5 -0.5]");
    expectOutput("inverse of i", "[i]\nI", "[-i]");
    expectOutput("inverse of 1+i", "[1+i]\nI", "[0.5-0.5i]");
    expectOutput("inverse 3x3", "[1 2 3; 0 1 4; 5 6 0]\nI", "[-24 18 5; 20 -15 -4; -5 4 1]");
    expectError("inverse of zero", "[0]\nI");
    expectError("inverse of singular", "[1 2; 2 4]\nI");
    expectError("inverse of singular decimals", "[0.1 0.2; 0.3 0.6]\nI");
    expectError("inverse of non-square", "[1 2 3; 4 5 6]\nI");
}

void testBadInput() {
    expectOutput("extra spaces", "[ 1  2 ; 3 4 ]\n+\n[0 0; 0 0]", "[1 2; 3 4]");
    expectError("rows of different length (add)", "[1; 2 3]\n+\n[1; 2 3]");
    expectError("rows of different length (det)", "[1 2 3; 4 5]\nD");
    expectError("letter instead of a number", "[1 a]\n+\n[1 2]");
    expectError("unknown operator", "[1]\n%");
}

// these depend on the exact wording of your project sheet: check it
void testFormat() {
    check("exact spacing of a printed matrix", "[1 2;3 4]",
          runProgram("[1 2; 3 4]\n+\n[0 0; 0 0]"));
    // taken from the sample test file: round to four decimals
    check("format rounds to four decimals", "0.0658", complex_to_string(0.065789f, 0));
    check("format trims zeros", "15.2", complex_to_string(15.2f, 0));
    check("format removes negative zero", "0", complex_to_string(-0.00001f, 0));
}

int main() {
    testComplexText();
    testAddSubtract();
    testMultiply();
    testDivide();
    testPower();
    testTranspose();
    testDeterminant();
    testInverse();
    testBadInput();
    testFormat();

    cout << "Passed: " << passed << "  Failed: " << failed << endl;
    return failed == 0 ? 0 : 1;
}

