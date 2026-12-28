#ifndef Complex_h
#define Complex_h

#include <string>
using namespace std;

string formatNumber(float value);

class Complex {
private:
    float re;
    float im;

public:
    Complex(float r = 0, float i = 0) {
        re = r;
        im = i;
    }

    float real() const {
        return re;
    }

    float imag() const {
        return im;
    }

    Complex operator+(const Complex &other) const {
        return Complex(re + other.re, im + other.im);
    }

    Complex operator-(const Complex &other) const {
        return Complex(re - other.re, im - other.im);
    }

    Complex operator*(const Complex &other) const {
        return Complex(re * other.re - im * other.im,
                       re * other.im + im * other.re);
    }

    Complex operator/(const Complex &other) const {
        float denominator = other.re * other.re + other.im * other.im;
        if (denominator == 0)
            return Complex();
        return Complex((re * other.re + im * other.im) / denominator,
                       (im * other.re - re * other.im) / denominator);
    }

    float magnitude() const {
        float value = re * re + im * im;
        if (value == 0)
            return 0;

        float guess = value;
        for (int i = 0; i < 20; i++)
            guess = (guess + value / guess) / 2;
        return guess;
    }

    string toString() const;
};

#endif