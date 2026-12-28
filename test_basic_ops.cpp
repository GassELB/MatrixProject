// test_basic_ops.cpp - Member 3: Mark Emad (2500592)
#include "MatrixProject.h"

int main() {
    Matrix A(2, 2), T, P;
    A.set(0, 0, Complex(1, 0)); A.set(0, 1, Complex(-2.5f, 0));
    A.set(1, 0, Complex(4, 0)); A.set(1, 1, Complex(5.2f, 0));

    transposeMat(A, T); // Example 3: [1 4;-2.5 5.2]
    bool okPow = powMat(A, 2, P); // Example 2: [-9 -15.5;24.8 17.04]
    cout << "Expected T: [1 4;-2.5 5.2] | Actual: " << matrixToString(T) << "\n";
    cout << "Expected ^2: [-9 -15.5;24.8 17.04] | Actual: " << matrixToString(P) << "\n";

    Matrix M1(3, 3), M2(2, 3), R;
    bool okBadMul = mulMat(M1, M2, R); // Example 8 (size mismatch)
    cout << "Expected bad mul (3x3 * 2x3): ERROR | Actual: " << (okBadMul ? "OK" : "ERROR") << "\n";

    if (matrixToString(T) == "[1 4;-2.5 5.2]" && okPow
        && matrixToString(P) == "[-9 -15.5;24.8 17.04]" && !okBadMul)
        cout << "PASS\n";
    else
        cout << "FAIL\n";
    return 0;
}
