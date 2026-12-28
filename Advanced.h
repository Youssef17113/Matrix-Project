#ifndef Advanced_h
#define Advanced_h
#include <vector>
#include <cmath>
#include "Complex.h"
using namespace std;

namespace matrix_ops
{
    using Number = Complex;
    using Matrix = vector<vector<Number>>;
    using Value = Complex;
    const double EPS = 0.000001;

    inline double magnitude(const Complex& value)
    {
        double realPart = value.real();
        double imaginaryPart = value.imag();
        return sqrt(realPart * realPart + imaginaryPart * imaginaryPart);
    }

    inline bool validSquare(const Matrix& a)
    {
        if (a.size() == 0 || a.size() > 100)
            return false;

        for (size_t row = 0; row < a.size(); row++)
        {
            if (a[row].size() != a.size())
                return false;

            for (size_t col = 0; col < a.size(); col++)
            {
                Number x = a[row][col];
                if (!isfinite(x.real()) || !isfinite(x.imag()))
                    return false;
            }
        }
        return true;
    }
    inline int biggestRow(const Value a[][200], int n, int col)
    {
        int best = col;
        for (int row = col + 1; row < n; row++)
        {
            if (magnitude(a[row][col]) > magnitude(a[best][col]))
                best = row;
        }
        return best;
    }

    inline void swapRows(Value a[][200], int first, int second, int columns)
    {
        for (int col = 0; col < columns; col++)
        {
            Value temp = a[first][col];
            a[first][col] = a[second][col];
            a[second][col] = temp;
        }
    }

    inline bool determinant(const Matrix& input, Value& answer)
    {
        if (!validSquare(input))
            return false;

        int n = int(input.size());
        Value a[100][200];

        for (int row = 0; row < n; row++)
            for (int col = 0; col < n; col++)
                a[row][col] = input[row][col];

        Value det = 1;
        for (int k = 0; k < n; k++)
        {
            int best = biggestRow(a, n, k);
            if (magnitude(a[best][k]) < EPS)
            {
                answer = 0;
                return true;
            }

            if (best != k)
            {
                swapRows(a, k, best, n);
                det = Complex(0) - det;
            }

            Value pivot = a[k][k];
            det = det * pivot;

            for (int row = k + 1; row < n; row++)
            {
                Value factor = a[row][k] / pivot;
                for (int col = k; col < n; col++)
                    a[row][col] = a[row][col] - factor * a[k][col];
            }
        }

        if (!isfinite(det.real()) || !isfinite(det.imag()))
            return false;

        answer = det;
        return true;
    }

    inline bool inverse(const Matrix& input, Matrix& answer)
    {
        if (!validSquare(input))
            return false;

        int n = int(input.size());
        Value a[100][200] = {};

        for (int row = 0; row < n; row++)
        {
            for (int col = 0; col < n; col++)
                a[row][col] = input[row][col];

            a[row][n + row] = 1;
        }

        for (int k = 0; k < n; k++)
        {
            int best = biggestRow(a, n, k);
            if (magnitude(a[best][k]) < EPS)
                return false;

            if (best != k)
                swapRows(a, k, best, 2 * n);

            Value pivot = a[k][k];
            for (int col = 0; col < 2 * n; col++)
                a[k][col] = a[k][col] / pivot;

            for (int row = 0; row < n; row++)
            {
                if (row != k)
                {
                    Value factor = a[row][k];
                    for (int col = 0; col < 2 * n; col++)
                        a[row][col] = a[row][col] - factor * a[k][col];
                }
            }
        }
        Matrix result = input;
        for (int row = 0; row < n; row++)
        {
            for (int col = 0; col < n; col++)
            {
                Number x = Number(a[row][n + col]);
                if (!isfinite(x.real()) || !isfinite(x.imag()))
                    return false;
                result[row][col] = x;
            }
        }

        answer = result;
        return true;
    }
}

#endif