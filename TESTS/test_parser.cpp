#include "MatrixOps.h"
#include <iostream>
#include <string>

using namespace std;

void runTest(const string& testName, const string& input, bool expectedValid) {
    Matrix mat;
    bool actual = parseMatrix(input, mat);
    cout << testName << " | Input: " << input << endl;
    if (actual == expectedValid) {
        cout << " -> PASS";
        if (actual) cout << " (rows=" << mat.getRows() << ", cols=" << mat.getCols() << ")";
        cout << endl;
    } else {
        cout << " -> FAIL" << endl;
    }
    cout << "---------------------------" << endl;
}

int main() {
    runTest("Valid Float Matrix", "[10 2.13 3;-5 0 4;16.5 1 8]", true);
    runTest("Valid Complex Matrix", "[1+2i -3i;4-5.5i i]", true);
    runTest("Missing Bracket", "1 2;3 4]", false);
    runTest("Unequal Columns", "[1 -2.5 10;4 5.2]", false);
    runTest("Invalid Characters", "[1 abc;3 4]", false);
    runTest("Trailing Semicolon", "[1 2;3 4;]", false);
    runTest("Reject NaN", "[1 nan;3 4]", false);
    runTest("Reject Inf", "[1 inf;3 4]", false);
    return 0;
}