#include "MatrixOps.h"

bool Matrix::multiply(const Matrix& other, Matrix& result) const {
    if (cols != other.rows) return false;

    Matrix temp(rows, other.cols);   // عشان لو result هي نفسها this أو other
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < other.cols; j++) {
            cfloat sum = 0;
            for (int k = 0; k < cols; k++)
                sum += data[i][k] * other.data[k][j];
            temp.data[i][j] = sum;
        }
    }
    result = temp;
    return true;
}

bool Matrix::determinant(cfloat& result) const {
    if (rows != cols) return false;

    Matrix m = *this;                // نسخة، عشان الأصل مايتغيرش
    std::complex<double> det = 1.0;
    for (int c = 0; c < cols; c++) {
        int pivot = c;               // أكبر عنصر في العمود
        for (int r = c + 1; r < rows; r++)
            if (abs(m.data[r][c]) > abs(m.data[pivot][c])) pivot = r;

        if (abs(m.data[pivot][c]) == 0) {
            result = 0;
            return true;
        }
        if (pivot != c) {
            for (int k = 0; k < cols; k++) swap(m.data[pivot][k], m.data[c][k]);
            det = -det;              // تبديل صفين بيعكس الإشارة
        }
        det *= std::complex<double>(m.data[c][c]);

        for (int r = c + 1; r < rows; r++) {
            cfloat factor = m.data[r][c] / m.data[c][c];
            for (int k = c; k < cols; k++)
                m.data[r][k] -= factor * m.data[c][k];
        }
    }
    result = cfloat(det);
    return true;
}
