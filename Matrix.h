#ifndef Matrix_h
#define Matrix_h

#include "Complex.h"

const int MAX = 100;

class Matrix {
public:
    int rows;
    int cols;
    Complex data[MAX][MAX];

    Matrix() {
        rows = 0;
        cols = 0;
    }

    bool setSize(int newRows, int newCols) {
        if (newRows < 0 || newRows > MAX || newCols < 0 || newCols > MAX)
            return false;
        rows = newRows;
        cols = newCols;
        return true;
    }

    Complex get(int row, int col) const {
        return data[row][col];
    }

    void set(int row, int col, const Complex &value) {
        data[row][col] = value;
    }
};

#endif
