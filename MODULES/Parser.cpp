#include "MatrixOps.h"
#include <string>
#include <sstream>
#include <cstdlib>
#include <vector>
#include <cmath>

using namespace std;

bool parseComplex(const string& token, cfloat& val) {
    if (token.empty()) return false;
    float r = 0.0f;
    float im = 0.0f;

    size_t iPos = token.find('i');
    if (iPos == string::npos) {
        char* endPtr;
        r = strtof(token.c_str(), &endPtr);
        if (*endPtr != '\0' || !std::isfinite(r) || std::isnan(r) || std::isinf(r)) return false;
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
        if (*endPtr != '\0' || !std::isfinite(im) || std::isnan(im) || std::isinf(im)) return false;
    } else {
        string realStr = body.substr(0, splitPos);
        string imagStr = body.substr(splitPos);

        char* endR;
        r = strtof(realStr.c_str(), &endR);
        if (*endR != '\0' || !std::isfinite(r) || std::isnan(r) || std::isinf(r)) return false;

        if (imagStr == "+") im = 1.0f;
        else if (imagStr == "-") im = -1.0f;
        else {
            char* endI;
            im = strtof(imagStr.c_str(), &endI);
            if (*endI != '\0' || !std::isfinite(im) || std::isnan(im) || std::isinf(im)) return false;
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
        if (rowStr.empty() || tempData.size() >= 100) return false;

        stringstream colStream(rowStr);
        string token;
        vector<cfloat> currentRow;

        while (colStream >> token) {
            if (currentRow.size() >= 100) return false;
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