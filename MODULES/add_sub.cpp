#include "MatrixOps.h"

bool sameDimensions(const Matrix& a, const Matrix& b) {
    if (a.getRows() <= 0 || a.getCols() <= 0) return false;
    if (a.getRows() > 100 || a.getCols() > 100) return false;
    return (a.getRows() == b.getRows()) && (a.getCols() == b.getCols());
}

bool add(const Matrix& a, const Matrix& b, Matrix& result) {
    if (!sameDimensions(a, b)) {
        return false;
    }

    int r = a.getRows();
    int c = a.getCols();
    result = Matrix(r, c);

    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            float sumRe = a.getValue(i, j).real() + b.getValue(i, j).real();
            float sumIm = a.getValue(i, j).imag() + b.getValue(i, j).imag();
            result.setValue(i, j, cfloat(sumRe, sumIm));
        }
    }
    return true;
}

bool subtract(const Matrix& a, const Matrix& b, Matrix& result) {
    if (!sameDimensions(a, b)) {
        return false;
    }

    int r = a.getRows();
    int c = a.getCols();
    result = Matrix(r, c);

    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            float diffRe = a.getValue(i, j).real() - b.getValue(i, j).real();
            float diffIm = a.getValue(i, j).imag() - b.getValue(i, j).imag();
            result.setValue(i, j, cfloat(diffRe, diffIm));
        }
    }
    return true;
}
