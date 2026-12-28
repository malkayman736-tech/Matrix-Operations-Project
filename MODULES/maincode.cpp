// ==================== Person 6: Output, Validation, main ====================
#include "MatrixOps.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <string>
#include <cmath>
#include <cstdlib>

using namespace std;
bool parseMatrix(const string& input, Matrix& m);


// ===== 1) Format a number for printing =====
string formatFloat(float x) {
    ostringstream ss;
    ss << fixed << setprecision(4) << x;   // 4 decimal places
    string s = ss.str();
    while (s.back() == '0') s.pop_back();  // remove trailing zeros
    if (s.back() == '.') s.pop_back();     // remove a leftover decimal point
    if (s == "-0") s = "0";
    return s;
}

// ===== 2) Format a complex number =====
string formatComplex(float re, float im) {
    string r = formatFloat(re), i = formatFloat(im);
    if (i == "0") return r;                // no imaginary part
    if (i == "1") i = "";
    if (i == "-1") i = "-";
    i = i + "i";
    if (r == "0") return i;                // imaginary part only
    if (i[0] == '-') return r + i;
    return r + "+" + i;
}

// ===== 3) Print the matrix =====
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

// size up to 100x100 and every value is finite (no inf or nan)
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

// read a line and trim spaces from both ends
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
    bool two = (op == "+" || op == "-" || op == "*" || op == "/");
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
    return 0;
}
