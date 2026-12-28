// test_advanced_ops.cpp - Member 4: Belal Mohamed (2500182)
#include "MatrixProject.h"

int main() {
    Matrix A(2, 2);
    A.set(0, 0, Complex(4, 0)); A.set(0, 1, Complex(7, 0));
    A.set(1, 0, Complex(2, 0)); A.set(1, 1, Complex(6, 0));

    Complex det;
    bool okDet = detMat(A, det); // 4*6 - 7*2 = 10
    cout << "Expected det: 10 | Actual: " << fmtComplex(det) << "\n";

    Matrix Inv;
    bool okInv = invMat(A, Inv); // [0.6 -0.7;-0.2 0.4]
    cout << "Expected inv: [0.6 -0.7;-0.2 0.4] | Actual: " << matrixToString(Inv) << "\n";

    Matrix Sing(2, 2), BadInv;
    Sing.set(0, 0, Complex(1, 0)); Sing.set(0, 1, Complex(2, 0));
    Sing.set(1, 0, Complex(2, 0)); Sing.set(1, 1, Complex(4, 0));
    bool okSing = invMat(Sing, BadInv); // singular matrix -> false
    cout << "Expected singular inv: ERROR | Actual: " << (okSing ? "OK" : "ERROR") << "\n";

    if (okDet && fmtComplex(det) == "10" && okInv
        && matrixToString(Inv) == "[0.6 -0.7;-0.2 0.4]" && !okSing)
        cout << "PASS\n";
    else
        cout << "FAIL\n";
    return 0;
}
