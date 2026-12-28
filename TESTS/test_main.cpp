#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>
#include <cstdio>

using namespace std;

string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

void runTest(const string& testName, const string& inputData, const string& expectedOutput) {
    ofstream inFile("temp_in.txt");
    inFile << inputData;
    inFile.close();

    system("app.exe < temp_in.txt > temp_out.txt");

    ifstream outFile("temp_out.txt");
    stringstream buffer;
    buffer << outFile.rdbuf();
    outFile.close();

    string actual = trim(buffer.str());
    string expected = trim(expectedOutput);

    cout << "=== " << testName << " ===" << endl;
    cout << "Expected: " << expected << endl;
    cout << "Actual:   " << actual << endl;
    cout << "Result:   " << (actual == expected ? "[PASS]" : "[FAIL]") << "\n" << endl;

    remove("temp_in.txt");
    remove("temp_out.txt");
}

int main() {
    // 1. Add (Complex)
    runTest("Test 1: Add (Complex 2x2)",
            "[1+2i 3-i;4 2+5i]\n+\n[2-i 1+4i;-2+3i -2i]\n",
            "[3+i 4+3i;2+3i 2+3i]");

    // 2. Subtract
    runTest("Test 2: Subtract",
            "[5 3;2 1]\n-\n[2 1;1 4]\n",
            "[3 2;1 -3]");

    // 3. Divide (A / B)
    runTest("Test 3: Divide",
            "[1 2;3 4]\n/\n[2 0;0 2]\n",
            "[0.5 1;1.5 2]");

    // 4. Inverse (I)
    runTest("Test 4: Inverse",
            "[2 0;0 4]\nI\n",
            "[0.5 0;0 0.25]");

    // 5. Transpose (T)
    runTest("Test 5: Transpose",
            "[1 2 3;4 5 6]\nT\n",
            "[1 4;2 5;3 6]");

    // 6. Determinant (D)
    runTest("Test 6: Determinant",
            "[1 2;3 4]\nD\n",
            "-2");

    // 7. Power (^)
    runTest("Test 7: Power (A^2)",
            "[1 2;3 4]\n^\n2\n",
            "[7 10;15 22]");

    // 8. Error: Power = 0
    runTest("Test 8: Power = 0 (ERROR)",
            "[1 2;3 4]\n^\n0\n",
            "ERROR");

    // 9. Error: Singular Matrix Division
    runTest("Test 9: Divide by Singular (ERROR)",
            "[1 2;3 4]\n/\n[1 2;2 4]\n",
            "ERROR");

    // 10. Error: Dimension Mismatch
    runTest("Test 10: Dimension Mismatch (ERROR)",
            "[1 2;3 4]\n+\n[1 2 3;4 5 6;7 8 9]\n",
            "ERROR");

    return 0;
}
