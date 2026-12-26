#ifndef Output_h
#define Output_h

#include <string>
#include "Matrix.h"
#include "Complex.h"
using namespace std;

string integerToString(long long number) {
    if (number == 0)
        return "0";

    string result = "";
    while (number > 0) {
        int digit = static_cast<int>(number % 10);
        result = char('0' + digit) + result;
        number /= 10;
    }
    return result;
}

string formatNumber(float value) {
    bool negative = value < 0;
    if (negative)
        value = -value;

    long long scaled = static_cast<long long>(value * 10000 + 0.5f);
    if (scaled == 0)
        return "0";

    long long whole = scaled / 10000;
    int fraction = static_cast<int>(scaled % 10000);
    string result = integerToString(whole);

    if (fraction != 0) {
        string decimal = integerToString(fraction);
        while (decimal.length() < 4)
            decimal = "0" + decimal;
        while (decimal[decimal.length() - 1] == '0')
            decimal.erase(decimal.length() - 1, 1);
        result += "." + decimal;
    }

    if (negative)
        result = "-" + result;
    return result;
}

string Complex::toString() const {
    string realText = formatNumber(real());
    string imagText = formatNumber(imag());

    // Decide from the rounded text so tiny residuals do not print as "10i".
    if (imagText == "0")
        return realText;
    if (imagText == "1")
        imagText = "i";
    else if (imagText == "-1")
        imagText = "-i";
    else
        imagText += "i";

    if (realText == "0")
        return imagText;
    if (imagText[0] == '-')
        return realText + imagText;
    return realText + "+" + imagText;
}

string matrixToString(const Matrix &m) {
    string result = "[";
    for (int row = 0; row < m.rows; row++) {
        if (row > 0)
            result += ";";
        for (int col = 0; col < m.cols; col++) {
            if (col > 0)
                result += " ";
            result += m.data[row][col].toString();
        }
    }
    result += "]";
    return result;
}

#endif

