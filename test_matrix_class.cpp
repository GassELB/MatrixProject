// test_matrix_class.cpp - Member 1: Youssef Khaled (2500673)
#include "MatrixProject.h"

int main() {
    Complex c1(1, 2), c2(3, -1);
    Complex prod = c1.mul(c2); // (1+2i)(3-i) = 5+5i
    cout << "Expected (1+2i)*(3-i): 5+5i | Actual: " << fmtComplex(prod) << "\n";

    Matrix M(2, 2);
    M.set(0, 0, Complex(1, 0)); M.set(0, 1, Complex(2, 0));
    M.set(1, 0, Complex(3, 0)); M.set(1, 1, Complex(4, 0));
    M.swapRows(0, 1);
    cout << "Expected swapRows: [3 4;1 2] | Actual: " << matrixToString(M) << "\n";

    Matrix Rect(2, 3);
    bool sq = Rect.isSquare(); // expected: false
    cout << "Expected 2x3 isSquare: FALSE | Actual: " << (sq ? "TRUE" : "FALSE") << "\n";

    if (fmtComplex(prod) == "5+5i" && matrixToString(M) == "[3 4;1 2]" && !sq)
        cout << "PASS\n";
    else
        cout << "FAIL\n";
    return 0;
}
