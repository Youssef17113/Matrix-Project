#ifndef Operations_h
#define Operations_h

#include "Matrix.h"
#include "Advanced.h"
using namespace std;

inline void matrixToArrays(const Matrix& source,
                           float realPart[MAX][MAX], float imagPart[MAX][MAX]) {
    for (int row = 0; row < source.rows; row++) {
        for (int col = 0; col < source.cols; col++) {
            realPart[row][col] = source.data[row][col].real();
            imagPart[row][col] = source.data[row][col].imag();
        }
    }
}

inline void arraysToMatrix(float realPart[MAX][MAX], float imagPart[MAX][MAX],
                           int rows, int cols, Matrix& result) {
    result.setSize(rows, cols);
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++)
            result.data[row][col] = Complex(realPart[row][col], imagPart[row][col]);
    }
}

inline bool member3Calculate(const Matrix& a, const Matrix& b,
                             Matrix& result, char operation) {
    int resultRows = a.rows;
    int resultCols = a.cols;

    if (operation == '+' || operation == '-') {
        if (a.rows != b.rows || a.cols != b.cols)
            return false;
    } else if (operation == '*') {
        if (a.cols != b.rows)
            return false;
        resultCols = b.cols;
    } else if (operation == 'T') {
        resultRows = a.cols;
        resultCols = a.rows;
    } else {
        return false;
    }

    float ar[MAX][MAX] = {};
    float ai[MAX][MAX] = {};
    float br[MAX][MAX] = {};
    float bi[MAX][MAX] = {};
    float rr[MAX][MAX] = {};
    float ri[MAX][MAX] = {};
    matrixToArrays(a, ar, ai);
    if (operation != 'T')
        matrixToArrays(b, br, bi);

    if (operation == '+') {
        for (int row = 0; row < a.rows; row++)
            for (int col = 0; col < a.cols; col++) {
                rr[row][col] = ar[row][col] + br[row][col];
                ri[row][col] = ai[row][col] + bi[row][col];
            }
    } else if (operation == '-') {
        for (int row = 0; row < a.rows; row++)
            for (int col = 0; col < a.cols; col++) {
                rr[row][col] = ar[row][col] - br[row][col];
                ri[row][col] = ai[row][col] - bi[row][col];
            }
    } else if (operation == '*') {
        for (int row = 0; row < a.rows; row++)
            for (int col = 0; col < b.cols; col++)
                for (int k = 0; k < a.cols; k++) {
                    rr[row][col] += ar[row][k] * br[k][col] - ai[row][k] * bi[k][col];
                    ri[row][col] += ar[row][k] * bi[k][col] + ai[row][k] * br[k][col];
                }
    } else {
        for (int row = 0; row < a.rows; row++)
            for (int col = 0; col < a.cols; col++) {
                rr[col][row] = ar[row][col];
                ri[col][row] = ai[row][col];
            }
    }

    arraysToMatrix(rr, ri, resultRows, resultCols, result);
    return true;
}

inline bool add(const Matrix& a, const Matrix& b, Matrix& result) {
    return member3Calculate(a, b, result, '+');
}

inline bool subtract(const Matrix& a, const Matrix& b, Matrix& result) {
    return member3Calculate(a, b, result, '-');
}

inline bool multiply(const Matrix& a, const Matrix& b, Matrix& result) {
    return member3Calculate(a, b, result, '*');
}

inline bool transpose(const Matrix& a, Matrix& result) {
    Matrix unused;
    return member3Calculate(a, unused, result, 'T');
}

inline bool power(const Matrix& a, int exponent, Matrix& result) {
    if (a.rows == 0 || a.rows != a.cols || exponent < 0)
        return false;

    float ar[MAX][MAX] = {};
    float ai[MAX][MAX] = {};
    float rr[MAX][MAX] = {};
    float ri[MAX][MAX] = {};
    float temp[MAX][MAX] = {};
    float tempImag[MAX][MAX] = {};
    matrixToArrays(a, ar, ai);

    for (int row = 0; row < a.rows; row++)
        for (int col = 0; col < a.cols; col++)
            rr[row][col] = (row == col) ? 1.0f : 0.0f;

    for (int step = 0; step < exponent; step++) {
        for (int row = 0; row < a.rows; row++)
            for (int col = 0; col < a.cols; col++) {
                temp[row][col] = 0;
                tempImag[row][col] = 0;
                for (int k = 0; k < a.cols; k++) {
                    temp[row][col] += rr[row][k] * ar[k][col] - ri[row][k] * ai[k][col];
                    tempImag[row][col] += rr[row][k] * ai[k][col] + ri[row][k] * ar[k][col];
                }
            }
        for (int row = 0; row < a.rows; row++)
            for (int col = 0; col < a.cols; col++) {
                rr[row][col] = temp[row][col];
                ri[row][col] = tempImag[row][col];
            }
    }

    arraysToMatrix(rr, ri, a.rows, a.cols, result);
    return true;
}

inline matrix_ops::Matrix toAdvancedMatrix(const Matrix& source) {
    matrix_ops::Matrix result(source.rows,
        vector<matrix_ops::Number>(source.cols));
    for (int row = 0; row < source.rows; row++)
        for (int col = 0; col < source.cols; col++)
            result[row][col] = matrix_ops::Number(source.data[row][col].real(),
                                                  source.data[row][col].imag());
    return result;
}

inline bool fromAdvancedMatrix(const matrix_ops::Matrix& source, Matrix& result) {
    if (source.size() > MAX)
        return false;
    int cols = source.empty() ? 0 : static_cast<int>(source[0].size());
    if (cols > MAX)
        return false;
    if (!result.setSize(static_cast<int>(source.size()), cols))
        return false;
    for (int row = 0; row < result.rows; row++) {
        if (source[row].size() != static_cast<size_t>(cols))
            return false;
        for (int col = 0; col < result.cols; col++)
            result.data[row][col] = Complex(source[row][col].real(), source[row][col].imag());
    }
    return true;
}

inline bool inverseMatrix(const Matrix& a, Matrix& result) {
    matrix_ops::Matrix convertedResult;
    if (!matrix_ops::inverse(toAdvancedMatrix(a), convertedResult))
        return false;
    return fromAdvancedMatrix(convertedResult, result);
}

inline bool determinantValue(const Matrix& a, Complex& result) {
    matrix_ops::Value value;
    if (!matrix_ops::determinant(toAdvancedMatrix(a), value))
        return false;
    result = Complex(static_cast<float>(value.real()), static_cast<float>(value.imag()));
    return true;
}

inline bool divide(const Matrix& a, const Matrix& b, Matrix& result) {
    Matrix inverseB;
    if (!inverseMatrix(b, inverseB))
        return false;
    return multiply(a, inverseB, result);
}

#endif