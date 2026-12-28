#include <iostream>
#include <cmath>
#include "MatrixOps.h"

using namespace std;

void printMatrix(const Matrix& m) {
    for (int i = 0; i < m.getRows(); i++) {
        cout << "  ";
        for (int j = 0; j < m.getCols(); j++) {
            cout << "(" << m.getValue(i, j).real() << " + " << m.getValue(i, j).imag() << "i) ";
        }
        cout << endl;
    }
}

bool isEqual(const Matrix& a, const Matrix& b, float eps = 1e-4f) {
    if (a.getRows() != b.getRows() || a.getCols() != b.getCols())
        return false;

    for (int i = 0; i < a.getRows(); i++) {
        for (int j = 0; j < a.getCols(); j++) {
            if (std::abs(a.getValue(i, j) - b.getValue(i, j)) > eps)
                return false;
        }
    }
    return true;
}

int main() {
    Matrix A(2, 2);
    A.setValue(0, 0, cfloat(1, 2));
    A.setValue(0, 1, cfloat(3, -1));
    A.setValue(1, 0, cfloat(4, 0));
    A.setValue(1, 1, cfloat(2, 5));

    Matrix B(2, 2);
    B.setValue(0, 0, cfloat(2, -1));
    B.setValue(0, 1, cfloat(1, 4));
    B.setValue(1, 0, cfloat(-2, 3));
    B.setValue(1, 1, cfloat(0, -2));

    Matrix expectedAdd(2, 2);
    expectedAdd.setValue(0, 0, cfloat(3, 1));
    expectedAdd.setValue(0, 1, cfloat(4, 3));
    expectedAdd.setValue(1, 0, cfloat(2, 3));
    expectedAdd.setValue(1, 1, cfloat(2, 3));

    Matrix expectedSub(2, 2);
    expectedSub.setValue(0, 0, cfloat(-1, 3));
    expectedSub.setValue(0, 1, cfloat(2, -5));
    expectedSub.setValue(1, 0, cfloat(6, -3));
    expectedSub.setValue(1, 1, cfloat(2, 7));

    Matrix sumRes, subRes;

    // 1. Add
    cout << "=== Test 1: Add (A + B) ===" << endl;
    bool addOk = add(A, B, sumRes);
    cout << "Expected:" << endl;
    printMatrix(expectedAdd);
    cout << "Actual:" << endl;
    if (addOk) printMatrix(sumRes);
    if (addOk && isEqual(sumRes, expectedAdd))
        cout << "Result: [PASS]\n" << endl;
    else
        cout << "Result: [FAIL]\n" << endl;

    // 2. Subtract
    cout << "=== Test 2: Subtract (A - B) ===" << endl;
    bool subOk = subtract(A, B, subRes);
    cout << "Expected:" << endl;
    printMatrix(expectedSub);
    cout << "Actual:" << endl;
    if (subOk) printMatrix(subRes);
    if (subOk && isEqual(subRes, expectedSub))
        cout << "Result: [PASS]\n" << endl;
    else
        cout << "Result: [FAIL]\n" << endl;

    // 3. Dimension Mismatch
    cout << "=== Test 3: Dimension Mismatch (2x2 vs 3x3) ===" << endl;
    Matrix C(3, 3);
    Matrix errRes;
    bool errOk = !add(A, C, errRes) && !subtract(A, C, errRes);
    cout << "Expected: ERROR" << endl;
    cout << "Actual: " << (errOk ? "ERROR" : "NO ERROR") << endl;
    cout << "Result: " << (errOk ? "[PASS]" : "[FAIL]") << endl;

    return 0;
}
