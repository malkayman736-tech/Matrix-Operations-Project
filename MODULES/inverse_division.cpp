#include "MatrixOps.h"
#include <cmath>
#include <algorithm>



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
//


bool Matrix::inverse(Matrix& result) const {
    if (rows > 100 || cols > 100 || rows != cols || rows<=0) return false;
    

    int n = rows;
    cfloat aug[100][200];

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            aug[i][j] = data[i][j];
            aug[i][j + n] = (i == j) ? cfloat(1.0f, 0.0f) : cfloat(0.0f, 0.0f);
        }
    }
    //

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

        //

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
//

bool Matrix::divide(const Matrix& other, Matrix& result) const {
    if (cols != other.getRows() || other.getRows() != other.getCols()) return false;

    Matrix invB;
    if (!other.inverse(invB)) {
        return false;
    }

    if (cols != invB.rows) {
        return false;
    }

    result = Matrix(rows, invB.cols);

    for (int i= 0; i < rows; i++) {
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
