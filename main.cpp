// main.cpp - Integrated Matrix Calculator (Member 4: Belal Mohamed - 2500182)
#include "MatrixProject.h"

int main() {
    string line1, opLine;
    if (!getline(cin, line1)) { printError(); return 0; }
    if (!getline(cin, opLine)) { printError(); return 0; }

    Matrix A;
    if (!parseMatrix(line1, A)) { printError(); return 0; }

    string op = trim(opLine);
    Matrix R;

    if (op == "T") {
        transposeMat(A, R);
        cout << matrixToString(R) << "\n";
    } else if (op == "D") {
        Complex det;
        if (!detMat(A, det)) printError();
        else cout << fmtComplex(det) << "\n";
    } else if (op == "I") {
        if (!invMat(A, R)) printError();
        else cout << matrixToString(R) << "\n";
    } else if (op == "^") {
        string expLine;
        int p = 0;
        if (!getline(cin, expLine) || !parsePosInt(expLine, p) || !powMat(A, p, R))
            printError();
        else
            cout << matrixToString(R) << "\n";
    } else if (op == "+" || op == "-" || op == "*" || op == "/") {
        string line2;
        Matrix B;
        if (!getline(cin, line2) || !parseMatrix(line2, B)) {
            printError();
            return 0;
        }
        bool ok = false;
        if (op == "+") ok = addMat(A, B, R);
        else if (op == "-") ok = subMat(A, B, R);
        else if (op == "*") ok = mulMat(A, B, R);
        else if (op == "/") ok = divMat(A, B, R);

        if (!ok) printError();
        else cout << matrixToString(R) << "\n";
    } else {
        printError();
    }

    return 0;
}
