#include <iostream>
#include <complex>
#include <cmath>
#include <algorithm>
using namespace std;



// اختصار لنوع العنصر عشان يقبل الأعداد المركبة والحقيقية عادي
typedef complex<float> cfloat;

class Matrix {
private:
    int rows;
    int cols;
    cfloat data[100][100];

public:
    // Constructors
    Matrix(int r = 0, int c = 0);

    // Getters & Setters (عشان باقي التيم أو الـ test main يستخدموهم)
    int getRows() const;
    int getCols() const;
    void setValue(int r, int c, cfloat val);
    cfloat getValue(int r, int c) const;

    // result = this * other  (false لو المقاسات مش مناسبة)
    bool multiply(const Matrix& other, Matrix& result) const;

    // false لو المصفوفة مش مربعة
    bool determinant(cfloat& result) const;


};



// ===== Basic functions =====

Matrix::Matrix(int r, int c) : rows(r), cols(c), data() {}

int Matrix::getRows() const { return rows; }
int Matrix::getCols() const { return cols; }

void Matrix::setValue(int r, int c, cfloat val) { data[r][c] = val; }
cfloat Matrix::getValue(int r, int c) const { return data[r][c]; }

// ===== Multiply & Determinant =====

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
    complex<double> det = 1.0;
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
        det *= complex<double>(m.data[c][c]);

        for (int r = c + 1; r < rows; r++) {
            cfloat factor = m.data[r][c] / m.data[c][c];
            for (int k = c; k < cols; k++)
                m.data[r][k] -= factor * m.data[c][k];
        }
    }
    result = cfloat(det);
    return true;
}

// ===== Test =====

// مقارنة رقمين float بسماحية 0.01 عشان التقريب
bool isClose(float a, float b) {
    return fabs(a - b) < 0.01f;
}

bool areComplexClose(cfloat a, cfloat b) {
    return isClose(a.real(), b.real()) && isClose(a.imag(), b.imag());
}

bool areMatricesEqual(const Matrix& actual, const Matrix& expected) {
    if (actual.getRows() != expected.getRows() || actual.getCols() != expected.getCols())
        return false;
    for (int i = 0; i < actual.getRows(); i++)
        for (int j = 0; j < actual.getCols(); j++)
            if (!areComplexClose(actual.getValue(i, j), expected.getValue(i, j)))
                return false;
    return true;
}

void printComplex(cfloat v) {
    cout << v.real();
    if (v.imag() != 0) {
        if (v.imag() > 0) cout << "+";
        cout << v.imag() << "i";
    }
}

// طباعة المصفوفة بنفس فورمات المشروع
void printMatrixSimple(const Matrix& M) {
    cout << "[";
    for (int i = 0; i < M.getRows(); i++) {
        for (int j = 0; j < M.getCols(); j++) {
            printComplex(M.getValue(i, j));
            if (j < M.getCols() - 1) cout << " ";
        }
        if (i < M.getRows() - 1) cout << ";";
    }
    cout << "]";
}

int main() {
    // A = [1 -2.5;4 5.2]
    Matrix A(2, 2);
    A.setValue(0, 0, 1);
    A.setValue(0, 1, -2.5f);
    A.setValue(1, 0, 4);
    A.setValue(1, 1, 5.2f);

    // 1. Determinant
    cout << "--- Testing Determinant ---" << endl;
    cfloat expectedDet = 15.2f;
    cfloat actualDet;
    bool detOk = A.determinant(actualDet);

    cout << "Expected Output: ";
    printComplex(expectedDet);
    cout << endl;

    cout << "Actual Output:   ";
    if (detOk) printComplex(actualDet);
    else cout << "ERROR";
    cout << endl;

    cout << "Result: " << (detOk && areComplexClose(actualDet, expectedDet) ? "PASS" : "FAIL") << endl << endl;

    // 2. Multiplication: B = [2 0;1 3]
    cout << "--- Testing Multiplication (A * B) ---" << endl;
    Matrix B(2, 2);
    B.setValue(0, 0, 2);
    B.setValue(0, 1, 0);
    B.setValue(1, 0, 1);
    B.setValue(1, 1, 3);

    Matrix expectedMul(2, 2);
    expectedMul.setValue(0, 0, -0.5f);
    expectedMul.setValue(0, 1, -7.5f);
    expectedMul.setValue(1, 0, 13.2f);
    expectedMul.setValue(1, 1, 15.6f);

    Matrix actualMul;
    bool mulOk = A.multiply(B, actualMul);

    cout << "Expected Output: ";
    printMatrixSimple(expectedMul);
    cout << endl;

    cout << "Actual Output:   ";
    if (mulOk) printMatrixSimple(actualMul);
    else cout << "ERROR";
    cout << endl;

    cout << "Result: " << (mulOk && areMatricesEqual(actualMul, expectedMul) ? "PASS" : "FAIL") << endl;
    return 0;
}