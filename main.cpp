// Matrix Operations Project - كل الأجزاء في ملف واحد
#include <algorithm>
#include <cmath>
#include <complex>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

typedef complex<float> cfloat;

class Matrix {
    int rows, cols;
    vector<vector<cfloat>> data;
public:
    Matrix(int r = 0, int c = 0);
    int getRows() const;
    int getCols() const;
    void setValue(int r, int c, cfloat val);
    cfloat getValue(int r, int c) const;
    bool multiply(const Matrix& other, Matrix& result) const;
    bool determinant(cfloat& result) const;
    bool inverse(Matrix& result) const;
    bool divide(const Matrix& other, Matrix& result) const;
};
bool parseMatrix(const string& input, Matrix& m);


// ==================== Matrix class + Inverse + Divide ====================
Matrix::Matrix(int r, int c) {
    rows = r;
    cols = c;
    data.assign(r, std::vector<cfloat>(c, cfloat(0.0f, 0.0f)));
}

int Matrix::getRows() const {
    return rows;
}

int Matrix::getCols() const {
    return cols;
}

void Matrix::setValue(int r, int c, cfloat val) {
    data[r][c] = val;
}

cfloat Matrix::getValue(int r, int c) const {
    return data[r][c];
}

// 1. دالة الـ Inverse باستخدام Gauss-Jordan Elimination
bool Matrix::inverse(Matrix& result) const {
    if (rows != cols || rows <= 0) {
        return false;
    }

    int n = rows;
    cfloat aug[100][200];

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            aug[i][j] = data[i][j];
            aug[i][j + n] = (i == j) ? cfloat(1.0f, 0.0f) : cfloat(0.0f, 0.0f);
        }
    }

    for (int i = 0; i < n; i++) {
        if (std::abs(aug[i][i]) < 1e-6f) {
            int swapRow = -1;
            for (int r = i + 1; r < n; r++) {
                if (std::abs(aug[r][i]) > 1e-6f) {
                    swapRow = r;
                    break;
                }
            }
            if (swapRow == -1) return false;

            for (int j = 0; j < 2 * n; j++) {
                std::swap(aug[i][j], aug[swapRow][j]);
            }
        }

        cfloat pivot = aug[i][i];
        for (int j = 0; j < 2 * n; j++) {
            aug[i][j] /= pivot;
        }

        for (int k = 0; k < n; k++) {
            if (k != i) {
                cfloat factor = aug[k][i];
                for (int j = 0; j < 2 * n; j++) {
                    aug[k][j] -= factor * aug[i][j];
                }
            }
        }
    }

    result = Matrix(n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            result.data[i][j] = aug[i][j + n];
        }
    }

    return true;
}

// 2. دالة القسمة (A / B = A * B^-1)
bool Matrix::divide(const Matrix& other, Matrix& result) const {
    Matrix invB;
    if (!other.inverse(invB)) {
        return false;
    }

    if (cols != invB.rows) {
        return false;
    }

    result = Matrix(rows, invB.cols);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < invB.cols; j++) {
            cfloat sum(0.0f, 0.0f);
            for (int k = 0; k < cols; k++) {
                sum += data[i][k] * invB.data[k][j];
            }
            result.data[i][j] = sum;
        }
    }

    return true;
}

// ==================== Parser ====================
bool parseComplex(const string& token, cfloat& val) {
    if (token.empty()) return false;
    float r = 0.0f;
    float im = 0.0f;

    size_t iPos = token.find('i');
    if (iPos == string::npos) {
        char* endPtr;
        r = strtof(token.c_str(), &endPtr);
        if (*endPtr != '\0') return false;
        val = cfloat(r, im);
        return true;
    }

    if (iPos != token.length() - 1) return false;

    string body = token.substr(0, token.length() - 1);

    if (body.empty() || body == "+") {
        val = cfloat(0.0f, 1.0f);
        return true;
    }
    if (body == "-") {
        val = cfloat(0.0f, -1.0f);
        return true;
    }

    size_t splitPos = string::npos;
    for (size_t k = 1; k < body.length(); k++) {
        if (body[k] == '+' || body[k] == '-') {
            splitPos = k;
        }
    }

    if (splitPos == string::npos) {
        char* endPtr;
        im = strtof(body.c_str(), &endPtr);
        if (*endPtr != '\0') return false;
    } else {
        string realStr = body.substr(0, splitPos);
        string imagStr = body.substr(splitPos);

        char* endR;
        r = strtof(realStr.c_str(), &endR);
        if (*endR != '\0') return false;

        if (imagStr == "+") im = 1.0f;
        else if (imagStr == "-") im = -1.0f;
        else {
            char* endI;
            im = strtof(imagStr.c_str(), &endI);
            if (*endI != '\0') return false;
        }
    }

    val = cfloat(r, im);
    return true;
}

bool parseMatrix(const string& input, Matrix& mat) {
    if (input.length() < 3 || input[0] != '[' || input[input.length() - 1] != ']') {
        return false;
    }

    string inner = input.substr(1, input.length() - 2);

    if (inner.empty() || inner[inner.length() - 1] == ';') return false;

    stringstream rowStream(inner);
    string rowStr;
    vector<vector<cfloat>> tempData;
    int cols = 0;

    while (getline(rowStream, rowStr, ';')) {
        if (rowStr.empty()) return false;

        stringstream colStream(rowStr);
        string token;
        vector<cfloat> currentRow;

        while (colStream >> token) {
            cfloat val;
            if (!parseComplex(token, val)) {
                return false;
            }
            currentRow.push_back(val);
        }

        if (currentRow.empty()) return false;

        if (tempData.empty()) {
            cols = static_cast<int>(currentRow.size());
        } else if (static_cast<int>(currentRow.size()) != cols) {
            return false;
        }

        tempData.push_back(currentRow);
    }

    int rows = static_cast<int>(tempData.size());
    if (rows == 0 || cols == 0) return false;

    mat = Matrix(rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            mat.setValue(i, j, tempData[i][j]);
        }
    }

    return true;
}

// ==================== Add + Subtract ====================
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

// ==================== Multiply + Determinant ====================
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
    if (rows != cols || rows <= 0) return false;

    Matrix m = *this;                // نسخة، عشان الأصل مايتغيرش
    complex<double> det = 1.0;
    for (int c = 0; c < cols; c++) {
        int pivot = c;               // أكبر عنصر في العمود
        for (int r = c + 1; r < rows; r++)
            if (abs(m.data[r][c]) > abs(m.data[pivot][c])) pivot = r;

        if (abs(m.data[pivot][c]) < 1e-6f) {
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

// ==================== Transpose + Power ====================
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
    if (rows != cols || rows <= 0) {
        return false;
    }

    // أي مصفوفة أس 0 = مصفوفة الوحدة (Identity Matrix)
    Matrix res(rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            res.setValue(i, j, (i == j) ? cfloat(1, 0) : cfloat(0, 0));
        }
    }

    if (n == 0) {
        result = res;
        return true;
    }

    // لو الأس سالب بنجيب الـ Inverse الأول
    Matrix base = A;
    if (n < 0) {
        if (!A.inverse(base)) {
            return false; // ملهاش معكوس
        }
        n = -n;
    }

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

// ==================== Person 6: Output, Validation, main ====================
// ===== 1) تجهيز رقم للطباعة =====
string formatFloat(float x) {
    ostringstream ss;
    ss << fixed << setprecision(4) << x;   // 4 أرقام عشرية
    string s = ss.str();
    while (s.back() == '0') s.pop_back();  // شيل الأصفار
    if (s.back() == '.') s.pop_back();     // شيل العلامة لوحدها
    if (s == "-0") s = "0";
    return s;
}

// ===== 2) تجهيز رقم مركب =====
string formatComplex(float re, float im) {
    string r = formatFloat(re), i = formatFloat(im);
    if (i == "0") return r;                // مفيش جزء تخيلي
    if (i == "1") i = "";
    if (i == "-1") i = "-";
    i = i + "i";
    if (r == "0") return i;                // تخيلي بس
    if (i[0] == '-') return r + i;
    return r + "+" + i;
}

// ===== 3) طباعة المصفوفة =====
void printMatrix(const Matrix& m) {
    cout << "[";
    for (int r = 0; r < m.getRows(); r++) {
        if (r > 0) cout << ";";
        for (int c = 0; c < m.getCols(); c++) {
            if (c > 0) cout << " ";
            cfloat z = m.getValue(r, c);
            cout << formatComplex(z.real(), z.imag());
        }
    }
    cout << "]" << endl;
}

// مقاس لحد 100x100 وكل القيم أرقام حقيقية (مش inf ولا nan)
bool validateMatrix(const Matrix& m) {
    if (m.getRows() < 1 || m.getCols() < 1) return false;
    if (m.getRows() > 100 || m.getCols() > 100) return false;
    for (int r = 0; r < m.getRows(); r++)
        for (int c = 0; c < m.getCols(); c++) {
            cfloat z = m.getValue(r, c);
            if (!isfinite(z.real()) || !isfinite(z.imag())) return false;
        }
    return true;
}

// تقرا سطر وتشيل المسافات من أوله وآخره
string readLine() {
    string s;
    getline(cin, s);
    size_t first = s.find_first_not_of(" \t\r");
    if (first == string::npos) return "";
    return s.substr(first, s.find_last_not_of(" \t\r") - first + 1);
}

bool readMatrix(Matrix& m) {
    return parseMatrix(readLine(), m) && validateMatrix(m); 
}

int fail() {
    cout << "ERROR" << endl;
    return 1;
}

int main() {
    Matrix A, B, R;
    if (!readMatrix(A)) return fail();
    string op = readLine();
    bool two = op == "+" || op == "-" || op == "*" || op == "/";
    if (two && !readMatrix(B)) return fail();

    bool ok = false;
    if (op == "+") ok = add(A, B, R);
    else if (op == "-") ok = subtract(A, B, R);
    else if (op == "*") ok = A.multiply(B, R);
    else if (op == "/") ok = A.divide(B, R);
    else if (op == "I") ok = A.inverse(R);
    else if (op == "T") { R = transpose(A); ok = true; }
    else if (op == "^") {
        string p = readLine();
        if (p.empty() || p.size() > 9 ||
            p.find_first_not_of("0123456789") != string::npos) return fail();
        int n = atoi(p.c_str());
        ok = n > 0 && matrixPower(A, n, R);
    }
    else if (op == "D") {
        cfloat d;
        if (!A.determinant(d) || !isfinite(d.real()) || !isfinite(d.imag())) return fail();
        cout << formatComplex(d.real(), d.imag()) << endl;
        return 0;
    }

    if (!ok || !validateMatrix(R)) return fail();
    printMatrix(R);
}