// test_parsing.cpp - Member 2: Gasser Sameh (2500235)
#include "MatrixProject.h"

int main() {
    Matrix M;
    bool okGood = parseMatrix("[1+2i -3i;4 -5+i]", M);
    cout << "Expected parse/fmt: [1+2i -3i;4 -5+i] | Actual: " << matrixToString(M) << "\n";

    Matrix Bad;
    bool okBad = parseMatrix("[1 2 3;4 5]", Bad); // Example 6 (uneven columns)
    cout << "Expected uneven matrix: ERROR | Actual: " << (okBad ? "OK" : "ERROR") << "\n";

    int p1 = 0, p2 = 0, p3 = 0;
    bool okP1 = parsePosInt("3", p1);
    bool okP2 = parsePosInt("0", p2);
    bool okP3 = parsePosInt("2.5", p3);
    cout << "Expected parsePosInt(3, 0, 2.5): OK, ERROR, ERROR | Actual: "
         << (okP1 ? "OK" : "ERROR") << ", "
         << (okP2 ? "OK" : "ERROR") << ", "
         << (okP3 ? "OK" : "ERROR") << "\n";

    if (okGood && matrixToString(M) == "[1+2i -3i;4 -5+i]" && !okBad && okP1 && p1 == 3 && !okP2 && !okP3)
        cout << "PASS\n";
    else
        cout << "FAIL\n";
    return 0;
}
