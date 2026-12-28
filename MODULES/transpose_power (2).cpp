#include "MatrixOps.h"

Matrix transpose(const Matrix& A) {
    int rows = A.getRows();
    int cols = A.getCols();

    if (rows <= 0 || cols <= 0) {
        return Matrix(0, 0);
    }

    Matrix result(cols, rows);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result.setValue(j, i, A.getValue(i, j));
        }
    }
    return result;
}

bool matrixPower(const Matrix& A, int n, Matrix& result) {
    int rows = A.getRows();
    int cols = A.getCols();

    // الأس ينفع للمصفوفة المربعة بس
    if (rows != cols || rows <= 0 || n<=0) {
        return false;
    }

    // أي مصفوفة أس 0 = مصفوفة الوحدة (Identity Matrix)
    Matrix res(rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            res.setValue(i, j, (i == j) ? cfloat(1, 0) : cfloat(0, 0));
        }
    }
    Matrix base = A;
    // حساب الأس باستخدام Binary Exponentiation
    while (n > 0) {
        if (n % 2 == 1) {
            Matrix temp;
            if (!res.multiply(base, temp)) return false;
            res = temp;
        }
        n /= 2;
        if (n > 0) {
            Matrix temp;
            if (!base.multiply(base, temp)) return false;
            base = temp;
        }
    }

    result = res;
    return true;
}
