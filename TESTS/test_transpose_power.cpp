#include <iostream>
#include <cmath>
#include "MatrixOps.h"
using namespace std;

Matrix transpose(const Matrix& A);
bool matrixPower(const Matrix& A, int n, Matrix& result);

void printTemp(const Matrix& M) {
    cout << "[";
    for (int i = 0; i < M.getRows(); i++) {
        for (int j = 0; j < M.getCols(); j++) {
            cfloat v = M.getValue(i, j);
            cout << v.real();
            if (v.imag() != 0) {
                if (v.imag() > 0) cout << "+";
                cout << v.imag() << "i";
            }
            if (j < M.getCols() - 1) cout << " ";
        }
        if (i < M.getRows() - 1) cout << ";";
    }
    cout << "]" << endl;
}

bool isClose(float a, float b) {
    return fabs(a - b) < 0.01f;
}

bool areMatricesEqual(const Matrix& actual, const Matrix& expected) {
    if (actual.getRows() != expected.getRows() || actual.getCols() != expected.getCols())
        return false;
    for (int i = 0; i < actual.getRows(); i++) {
        for (int j = 0; j < actual.getCols(); j++) {
            cfloat a = actual.getValue(i, j);
            cfloat e = expected.getValue(i, j);
            if (!isClose(a.real(), e.real()) || !isClose(a.imag(), e.imag()))
                return false;
        }
    }
    return true;
}

int main() {
    Matrix A(2, 2);
    A.setValue(0, 0, cfloat(1, 1));   // 1+i
    A.setValue(0, 1, cfloat(2, 0));   // 2
    A.setValue(1, 0, cfloat(0, -1));  // -i
    A.setValue(1, 1, cfloat(3, 0));   // 3

    cout << "=== Matrix A ===" << endl;
    printTemp(A);

    // 1. تجربة Transpose
    cout << "\n=== Transpose of A ===" << endl;
    Matrix expectedT(2, 2);
    expectedT.setValue(0, 0, cfloat(1, 1));
    expectedT.setValue(0, 1, cfloat(0, -1));
    expectedT.setValue(1, 0, cfloat(2, 0));
    expectedT.setValue(1, 1, cfloat(3, 0));

    Matrix actualT = transpose(A);
    cout << "Expected:" << endl;
    printTemp(expectedT);
    cout << "Actual:" << endl;
    printTemp(actualT);

    if (areMatricesEqual(actualT, expectedT))
        cout << "Result: PASS" << endl;
    else
        cout << "Result: FAIL" << endl;

    // 2. تجربة Power (A^2)
    cout << "\n=== A^2 ===" << endl;
    Matrix expectedP(2, 2);
    expectedP.setValue(0, 0, cfloat(0, 0));
    expectedP.setValue(0, 1, cfloat(8, 2));
    expectedP.setValue(1, 0, cfloat(1, -4));
    expectedP.setValue(1, 1, cfloat(9, -2));

    Matrix res;
    if (matrixPower(A, 2, res)) {
        cout << "Expected:" << endl;
        printTemp(expectedP);
        cout << "Actual:" << endl;
        printTemp(res);

        if (areMatricesEqual(res, expectedP))
            cout << "Result: PASS" << endl;
        else
            cout << "Result: FAIL" << endl;
    }
    else {
        cout << "Result: FAIL (ERROR)" << endl;
    }

    return 0;
}