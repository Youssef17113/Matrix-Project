#ifndef PARSER_H
#define PARSER_H

#include <iostream>
#include <string>
#include "Matrix.h"
using namespace std;

bool isSpace(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

string trim(string s) {
    int first = 0;
    int last = static_cast<int>(s.length()) - 1;

    while (first <= last && isSpace(s[first]))
        first++;
    while (last >= first && isSpace(s[last]))
        last--;

    return s.substr(first, last - first + 1);
}

bool parseNumber(string s, double &value) {
    value = 0;
    int length = static_cast<int>(s.length());
    if (length == 0)
        return false;

    int i = 0;
    bool negative = false;
    if (s[i] == '+' || s[i] == '-') {
        negative = (s[i] == '-');
        i++;
    }

    double number = 0;
    bool hasDigit = false;
    while (i < length && s[i] >= '0' && s[i] <= '9') {
        hasDigit = true;
        if (number > 1.7976931348623157e307)
            return false;
        number = number * 10 + (s[i] - '0');
        i++;
    }

    if (i < length && s[i] == '.') {
        i++;
        double place = 0.1;
        while (i < length && s[i] >= '0' && s[i] <= '9') {
            hasDigit = true;
            number += (s[i] - '0') * place;
            place /= 10;
            i++;
        }
    }

    if (!hasDigit)
        return false;

    int exponent = 0;
    bool exponentNegative = false;
    if (i < length && (s[i] == 'e' || s[i] == 'E')) {
        i++;
        if (i < length && (s[i] == '+' || s[i] == '-')) {
            exponentNegative = (s[i] == '-');
            i++;
        }

        int exponentDigits = 0;
        while (i < length && s[i] >= '0' && s[i] <= '9') {
            exponentDigits++;
            if (exponent > 10000)
                return false;
            exponent = exponent * 10 + (s[i] - '0');
            i++;
        }
        if (exponentDigits == 0)
            return false;
    }

    if (i != length)
        return false;

    // Apply the decimal exponent using repeated multiplication or division.
    int steps = exponent;
    if (steps > 10000)
        return false;
    for (int step = 0; step < steps; step++) {
        if (exponentNegative) {
            number /= 10;
        } else {
            if (number > 1.7976931348623157e307)
                return false;
            number *= 10;
        }
    }

    value = negative ? -number : number;
    return true;
}

bool parseImag(string s, double &value) {
    if (s == "" || s == "+") {
        value = 1;
        return true;
    }
    else if (s == "-") {
        value = -1;
        return true;
    }
    else
        return parseNumber(s, value);
}

bool parseComplex(string s, Complex &z) {
    double realPart = 0;
    double imagPart = 0;
    int len = static_cast<int>(s.length());
    if (len == 0)
        return false;

    for (int i = 0; i < len; i++) {
        char c = s[i];
        bool digit = (c >= '0' && c <= '9');
        if (!digit && c != '.' && c != 'e' && c != 'E' && c != '+' && c != '-' && c != 'i')
            return false;
    }

    if (s[len - 1] != 'i') {
        if (!parseNumber(s, realPart))
            return false;
        z = Complex(static_cast<float>(realPart), 0);
        return true;
    }

    s = s.substr(0, len - 1);
    len = static_cast<int>(s.length());

    for (int i = len - 1; i > 0; i--) {
        if ((s[i] == '+' || s[i] == '-') && s[i - 1] != 'e' && s[i - 1] != 'E') {
            if (!parseNumber(s.substr(0, i), realPart))
                return false;
            if (!parseImag(s.substr(i, len - i), imagPart))
                return false;
            z = Complex(static_cast<float>(realPart), static_cast<float>(imagPart));
            return true;
        }
    }

    if (!parseImag(s, imagPart))
        return false;
    z = Complex(0, static_cast<float>(imagPart));
    return true;
}

bool parsePower(string s, int &power) {
    s = trim(s);
    int length = static_cast<int>(s.length());
    if (length == 0)
        return false;

    int i = 0;
    bool negative = false;
    if (s[i] == '+' || s[i] == '-') {
        negative = (s[i] == '-');
        i++;
    }
    if (i == length)
        return false;

    long long limit = 2147483647;
    if (negative)
        limit++;

    long long magnitude = 0;
    for (; i < length; i++) {
        if (s[i] < '0' || s[i] > '9')
            return false;
        int digit = s[i] - '0';
        if (magnitude > (limit - digit) / 10)
            return false;
        magnitude = magnitude * 10 + digit;
    }

    if (negative) {
        if (magnitude == 2147483648LL)
            power = -2147483647 - 1;
        else
            power = static_cast<int>(-magnitude);
    } else {
        power = static_cast<int>(magnitude);
    }
    return true;
}

bool parseMatrix(string line, Matrix &m) {
    m.rows = 0;
    m.cols = 0;
    line = trim(line);

    int first = 0;
    int last = static_cast<int>(line.length()) - 1;
    if (last - first < 1 || line[first] != '[' || line[last] != ']')
        return false;

    string token = "";
    int rows = 0;
    int cols = 0;
    int count = 0;
    bool afterComma = false;

    for (int i = first + 1; i <= last; i++) {
        char c = line[i];
        bool endRow = (c == ';' || i == last);

        if (!endRow && c != ',' && !isSpace(c)) {
            token = token + c;
            continue;
        }

        if (token != "") {
            if (rows >= MAX || count >= MAX)
                return false;
            if (!parseComplex(token, m.data[rows][count]))
                return false;
            count++;
            token = "";
            afterComma = false;
        }

        if (c == ',') {
            if (count == 0 || afterComma)
                return false;
            afterComma = true;
        }

        if (endRow) {
            if (count == 0 || afterComma)
                return false;
            if (rows == 0)
                cols = count;
            else if (count != cols)
                return false;
            rows++;
            count = 0;
        }
    }

    m.rows = rows;
    m.cols = cols;
    return true;
}

#endif

