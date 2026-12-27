#include <iostream>
#include <string>
#include "parser.h"
#include "Output.h"
#include "Operations.h"

using namespace std;

int fail() {
    cout << "ERROR" << endl;
    return 1;
}

int main() {
    Matrix first;
    string line;
    if (!getline(cin, line) || !parseMatrix(line, first))
        return fail();

    string opLine;
    if (!getline(cin, opLine))
        return fail();
    opLine = trim(opLine);
    if (opLine.length() != 1)
        return fail();

    char operation = opLine[0];
    if (operation != '+' && operation != '-' && operation != '*' &&
        operation != '/' && operation != '^' && operation != 'T' &&
        operation != 'I' && operation != 'D')
        return fail();

    Matrix result;
    if (operation == 'D') {
        Complex value;
        if (!determinantValue(first, value))
            return fail();
        cout << value.toString() << endl;
        return 0;
    }

    if (operation == 'I') {
        if (!inverseMatrix(first, result))
            return fail();
    } else if (operation == 'T') {
        if (!transpose(first, result))
            return fail();
    } else if (operation == '^') {
        string powerLine;
        int exponent;
        if (!getline(cin, powerLine) || !parsePower(powerLine, exponent) ||
            !power(first, exponent, result))
            return fail();
    } else {
        Matrix second;
        if (!getline(cin, line) || !parseMatrix(line, second))
            return fail();

        bool ok = false;
        if (operation == '+')
            ok = add(first, second, result);
        else if (operation == '-')
            ok = subtract(first, second, result);
        else if (operation == '*')
            ok = multiply(first, second, result);
        else if (operation == '/')
            ok = divide(first, second, result);
        if (!ok)
            return fail();
    }

    cout << matrixToString(result) << endl;
    return 0;
}