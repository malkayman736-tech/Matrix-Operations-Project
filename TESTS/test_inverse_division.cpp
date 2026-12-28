#include <iostream>
#include <cmath>
#include "MatrixOps.h"
using namespace std;


bool matricesEqual(const Matrix& a, const Matrix& b, float eps = 1e-3f) {
    if (a.getRows() != b.getRows() || a.getCols() != b.getCols()) return false;
    for (int i = 0; i < a.getRows(); i++) {
        for (int j = 0; j < a.getCols(); j++) {
            if (abs(a.getValue(i, j).real() - b.getValue(i, j).real()) > eps ||
                abs(a.getValue(i, j).imag() - b.getValue(i, j).imag()) > eps) {
                return false;
            }
        }
    }
    return true;
}

int main() {

    Matrix A(2, 2);
    A.setValue(0, 0, cfloat(1, 0));
    A.setValue(0, 1, cfloat(-2.5, 0));
    A.setValue(1, 0, cfloat(4, 0));
    A.setValue(1, 1, cfloat(5.2, 0));

  
    Matrix expectedInv(2, 2);
    expectedInv.setValue(0, 0, cfloat(5.2f / 15.2f, 0));
    expectedInv.setValue(0, 1, cfloat(2.5f / 15.2f, 0));
    expectedInv.setValue(1, 0, cfloat(-4.0f / 15.2f, 0));
    expectedInv.setValue(1, 1, cfloat(1.0f / 15.2f, 0));

    Matrix invA;
    cout << "=== Test 1: Inverse ===" << endl;
    cout << "Expected: [0.342105 0.164474; -0.263158 0.0657895]" << endl;
    if (A.inverse(invA)) {
        cout << "Actual:   [";
        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < 2; j++) {
                cout << invA.getValue(i, j).real() << (j == 0 ? " " : "");
            }
            if (i == 0) cout << "; ";
        }
        cout << "]" << endl;
        cout << "Result:   " << (matricesEqual(invA, expectedInv) ? "PASS" : "FAIL") << endl;
    } else {
        cout << "Actual:   ERROR" << endl;
        cout << "Result:   FAIL" << endl;
    }

  
    Matrix expectedI(2, 2);
    expectedI.setValue(0, 0, cfloat(1, 0)); expectedI.setValue(0, 1, cfloat(0, 0));
    expectedI.setValue(1, 0, cfloat(0, 0)); expectedI.setValue(1, 1, cfloat(1, 0));

    Matrix divResult;
    cout << "\n=== Test 2: Division (A / A) ===" << endl;
    cout << "Expected: [1 0; 0 1]" << endl;
    if (A.divide(A, divResult)) {
        cout << "Actual:   [";
        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < 2; j++) {
                float val = divResult.getValue(i, j).real();
                if (abs(val) < 1e-5f) val = 0;
                cout << val << (j == 0 ? " " : "");
            }
            if (i == 0) cout << "; ";
        }
        cout << "]" << endl;
        cout << "Result:   " << (matricesEqual(divResult, expectedI) ? "PASS" : "FAIL") << endl;
    } else {
        cout << "Actual:   ERROR" << endl;
        cout << "Result:   FAIL" << endl;
    }

    return 0;
}
