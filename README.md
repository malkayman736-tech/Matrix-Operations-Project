# Matrix Operations Project

A C++ program for performing matrix operations with complex numbers (`cfloat`), including addition, subtraction, multiplication, division, inverse, determinant, transpose, and power.

## How to Run

Open a terminal in the project root folder and run:

* **Windows (PowerShell):** `g++ main.cpp -o app; if ($?) { .\app }`
* **Linux / macOS / CMD / Git Bash:** `g++ main.cpp -o app && ./app`

> **Note:** `main.cpp` is the complete, self-contained entry point of the project. The separate module files in `MODULES/` and unit test files in `TESTS/` are kept for reference and testing purposes only.

## Project Structure

* `main.cpp` — Complete integrated program.
* `MODULES/` — Individual modules developed by team members.
* `TESTS/` — Unit test files for separate modules.

## Running Unit Tests (Optional)

If you would like to run any of the 6 individual unit tests inside the `TESTS/` folder, compile the test file together with its corresponding module from `MODULES/` (adding `-I.` so the compiler finds `MatrixOps.h`).

> **Important Note:** Core `Matrix` class method definitions (`getRows`, `getCols`, `getValue`, `setValue`, etc.) are implemented inside `MODULES/inverse_division.cpp`. Therefore, when compiling other unit tests (such as `add_sub`, `parser`, or `transpose_power`), you must also link `MODULES/inverse_division.cpp` in the compile command.

For example, to run the inverse and division test:

* **Windows (PowerShell):** `g++ -I. TESTS/test_inverse_division.cpp MODULES/inverse_division.cpp -o test_inverse_division; if ($?) { .\test_inverse_division }`
* **Linux / macOS / CMD / Git Bash:** `g++ -I. TESTS/test_inverse_division.cpp MODULES/inverse_division.cpp -o test_inverse_division && ./test_inverse_division`

For the remaining unit tests:

* **Addition / Subtraction:** `g++ -I. TESTS/test_sub.cpp MODULES/add_sub.cpp MODULES/inverse_division.cpp -o test_sub`
* **Parser:** `g++ -I. TESTS/test_parser.cpp MODULES/Parser.cpp MODULES/inverse_division.cpp -o test_parser`
* **Transpose / Power** *(also requires `Multiplication-determinant.cpp`)*: `g++ -I. TESTS/test_transpose_power.cpp "MODULES/transpose_power (2).cpp" MODULES/Multiplication-determinant.cpp MODULES/inverse_division.cpp -o test_tp`
* **Multiply / Determinant** *(self-contained)*: `g++ -I. "TESTS/Test_ multiply and determinant.cpp" -o test_mult`
* **Main Test:** `g++ -I. TESTS/test_main.cpp -o test_main`

