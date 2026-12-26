#include "Advanced.h"
#include <iostream>
using namespace std;
using namespace matrix_ops;

int total = 0;
int failures = 0;

void check(bool ok, const char* name)
{
    total++;
    if (ok)
        cout << "PASS  " << name << '\n';
    else
    {
        cout << "FAIL  " << name << '\n';
        failures++;
    }
}

Matrix largeCase() {
    Matrix a(100, vector<Number>(100));
    for (int i = 0; i < 100; ++i) {
        a[i][i] = 1;
        if (i > 0) a[i][i - 1] = 0.5f;
    }
    swap(a.front(), a.back());
    return a;
}

bool matrixEqual(const Matrix& a, const Matrix& b) {
    if (a.size() != b.size()) return false;
    for (size_t row = 0; row < a.size(); ++row) {
        if (a[row].size() != b[row].size()) return false;
        for (size_t col = 0; col < a[row].size(); ++col) {
            if (fabs(a[row][col].real() - b[row][col].real()) > 1e-5f ||
                fabs(a[row][col].imag() - b[row][col].imag()) > 1e-5f)
                return false;
        }
    }
    return true;
}

bool identityProduct(const Matrix& a, const Matrix& b) {
    for (size_t i = 0; i < a.size(); ++i)
        for (size_t j = 0; j < a.size(); ++j) {
            Value sum = 0;
            for (size_t k = 0; k < a.size(); ++k)
                sum = sum + a[i][k] * b[k][j];
            Value expected = (i == j) ? 1.0f : 0.0f;
            Complex difference = sum - expected;
            if (sqrt(difference.real() * difference.real() +
                     difference.imag() * difference.imag()) >= 1e-4f)
                return false;
        }
    return true;
}

void expectInverse(Matrix a, const char* name) {
    Matrix b, original = a;
    bool ok = inverse(a, b) && matrixEqual(a, original) && validSquare(b) && b.size() == a.size();
    check(ok && identityProduct(a, b) && identityProduct(b, a), name);
}

void expectDeterminant(Matrix a, Value expected, const char* label) {
    Matrix original = a;
    Value d;
    bool valid = determinant(a, d);
    Complex difference = d - expected;
    check(valid &&
          sqrt(difference.real() * difference.real() + difference.imag() * difference.imag()) < 1e-5f &&
          matrixEqual(a, original), label);
}

void testInverse() {
    expectInverse({{1, -2.5f}, {4, 5.2f}}, "inverse decimal");
    expectInverse({{1, 2, 3}, {0, 1, 4}, {5, 6, 0}}, "inverse 3x3");
    expectInverse({{Number(1, 1), 2}, {3, Number(4, -1)}}, "inverse complex");
    expectInverse({{0, 1}, {2, 3}}, "inverse zero first pivot");
    expectInverse({{Number(0, 2)}}, "inverse 1x1 imaginary");
    expectInverse(largeCase(), "inverse 100x100");

    Matrix b;
    Matrix expected = {{-1, 1}, {1, -0.5f}};
    check(inverse({{1, 2}, {2, 2}}, b) && matrixEqual(b, expected), "inverse guide example");
    check(!inverse({{1, 2}, {2, 4}}, b), "inverse singular");
    check(!inverse({{0}}, b), "inverse zero");
    check(!inverse({{1e-7f}}, b), "inverse below EPS");
    check(!inverse({{1, 2, 3}, {4, 5, 6}}, b), "inverse rectangle");
    check(!inverse({}, b), "inverse empty");
    check(!inverse({{1, 2}, {3}}, b), "inverse ragged");
    check(!inverse(Matrix(101, vector<Number>(101)), b), "inverse oversize");
}

void testDeterminant() {
    expectDeterminant({{1, 2}, {2, 2}}, -2, "det guide example");
    expectDeterminant({{1, -2.5f}, {4, 5.2f}}, 15.2f, "det decimal");
    expectDeterminant({{1, 2, 3}, {0, 1, 4}, {5, 6, 0}}, 1, "det 3x3");
    expectDeterminant({{Number(1, 1), 2}, {3, Number(4, -1)}}, Value(-1, 3), "det complex");
    expectDeterminant({{0, 1}, {1, 0}}, -1, "det swap sign");
    expectDeterminant({{1, 2}, {2, 4}}, 0, "det singular");
    expectDeterminant({{Number(0, -2)}}, Value(0, -2), "det 1x1");
    expectDeterminant({{1e-7f, 0}, {0, 1e7f}}, 0, "det absolute EPS policy");
    expectDeterminant(largeCase(), -1, "det 100x100");

    Value d;
    check(!determinant({{1, 2, 3}, {4, 5, 6}}, d), "det rectangle");
    check(!determinant({}, d), "det empty");
    check(!determinant({{1, 2}, {3}}, d), "det ragged");
    check(!determinant(Matrix(101, vector<Number>(101)), d), "det oversize");
}

int main() {
    testInverse();
    testDeterminant();
    cout << "\nMember 4: " << total - failures << "/" << total << " passed\n";
    return failures ? 1 : 0;
}
