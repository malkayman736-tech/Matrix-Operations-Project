#ifndef MATRIXOPS_H
#define MATRIXOPS_H

#include <complex>
#include <vector>

using cfloat = std::complex<float>; 

class Matrix {
private:
    int rows;
    int cols;
    std::vector<std::vector<cfloat>> data;

public:
    // Constructors
    Matrix(int r = 0, int c = 0);

    // Basic Getters & Setters
    int getRows() const;
    int getCols() const;
    cfloat getValue(int r, int c) const;
    void setValue(int r, int c, cfloat val);

    // Core Matrix Operations (Your part + Team parts)
    bool inverse(Matrix& result) const;
    bool divide(const Matrix& other, Matrix& result) const;

    bool multiply(const Matrix& other, Matrix& result) const;
    bool determinant(cfloat& det) const;
};

// Standalone functions
bool sameDimensions(const Matrix& a, const Matrix& b);
bool add(const Matrix& a, const Matrix& b, Matrix& result);
bool subtract(const Matrix& a, const Matrix& b, Matrix& result);
Matrix transpose(const Matrix& A);
bool matrixPower(const Matrix& A, int n, Matrix& result);

#endif


