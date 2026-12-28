#ifndef MATRIX_PROJECT_H
#define MATRIX_PROJECT_H

#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <cstdlib>

using namespace std;

// ============================================================
// MEMBER 1: Complex & Matrix Classes (Youssef Khaled - 2500673)
// ============================================================

class Complex {
private:
    float re;
    float im;

public:
    Complex() : re(0.0f), im(0.0f) {}
    Complex(float r, float i = 0.0f) : re(r), im(i) {}

    float getRe() const { return re; }
    float getIm() const { return im; }

    Complex add(const Complex& o) const {
        return Complex(re + o.re, im + o.im);
    }

    Complex sub(const Complex& o) const {
        return Complex(re - o.re, im - o.im);
    }

    Complex mul(const Complex& o) const {
        return Complex(re * o.re - im * o.im, re * o.im + im * o.re);
    }

    Complex div(const Complex& o) const {
        float denom = o.re * o.re + o.im * o.im;
        return Complex((re * o.re + im * o.im) / denom,
                       (im * o.re - re * o.im) / denom);
    }

    float mag() const {
        return sqrt(re * re + im * im);
    }
};

class Matrix {
private:
    float realPart[100][100];
    float imagPart[100][100];
    int rows;
    int cols;

public:
    Matrix() : rows(0), cols(0) {}

    Matrix(int r, int c) {
        setSize(r, c);
    }

    int getRows() const { return rows; }
    int getCols() const { return cols; }

    void setSize(int r, int c) {
        rows = r;
        cols = c;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                realPart[i][j] = 0.0f;
                imagPart[i][j] = 0.0f;
            }
        }
    }

    Complex get(int r, int c) const {
        return Complex(realPart[r][c], imagPart[r][c]);
    }

    void set(int r, int c, const Complex& v) {
        realPart[r][c] = v.getRe();
        imagPart[r][c] = v.getIm();
    }

    bool isSquare() const {
        return rows > 0 && rows == cols;
    }

    bool sameSize(const Matrix& o) const {
        return rows == o.rows && cols == o.cols;
    }

    void swapRows(int r1, int r2) {
        if (r1 == r2) return;
        for (int j = 0; j < cols; j++) {
            float tr = realPart[r1][j];
            realPart[r1][j] = realPart[r2][j];
            realPart[r2][j] = tr;

            float ti = imagPart[r1][j];
            imagPart[r1][j] = imagPart[r2][j];
            imagPart[r2][j] = ti;
        }
    }
};

// ============================================================
// MEMBER 2: Parsing & Formatting (Gasser Sameh - 2500235)
// ============================================================

string trim(const string& s) {
    int start = 0;
    int end = (int)s.size() - 1;
    while (start <= end && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r' || s[start] == '\n'))
        start++;
    while (end >= start && (s[end] == ' ' || s[end] == '\t' || s[end] == '\r' || s[end] == '\n'))
        end--;
    if (start > end) return "";
    return s.substr(start, end - start + 1);
}

bool isFloatStr(const string& s) {
    if (s.empty()) return false;
    int i = 0;
    if (s[i] == '+' || s[i] == '-') i++;
    if (i >= (int)s.size()) return false;
    bool hasDigit = false;
    bool hasDot = false;
    for (; i < (int)s.size(); i++) {
        if (s[i] >= '0' && s[i] <= '9') {
            hasDigit = true;
        } else if (s[i] == '.' && !hasDot) {
            hasDot = true;
        } else {
            return false;
        }
    }
    return hasDigit;
}

bool parseComplex(const string& tok, Complex& out) {
    if (tok.empty()) return false;

    if (tok[tok.size() - 1] != 'i') {
        if (!isFloatStr(tok)) return false;
        out = Complex((float)atof(tok.c_str()), 0.0f);
        return true;
    }

    string body = tok.substr(0, tok.size() - 1);
    if (body.empty() || body == "+") {
        out = Complex(0.0f, 1.0f);
        return true;
    }
    if (body == "-") {
        out = Complex(0.0f, -1.0f);
        return true;
    }

    int split = -1;
    for (int k = (int)body.size() - 1; k >= 1; k--) {
        if (body[k] == '+' || body[k] == '-') {
            split = k;
            break;
        }
    }

    if (split == -1) {
        if (!isFloatStr(body)) return false;
        out = Complex(0.0f, (float)atof(body.c_str()));
        return true;
    }

    string reStr = body.substr(0, split);
    string imStr = body.substr(split);

    if (!isFloatStr(reStr)) return false;

    float imVal = 0.0f;
    if (imStr == "+") {
        imVal = 1.0f;
    } else if (imStr == "-") {
        imVal = -1.0f;
    } else {
        if (!isFloatStr(imStr)) return false;
        imVal = (float)atof(imStr.c_str());
    }

    out = Complex((float)atof(reStr.c_str()), imVal);
    return true;
}

bool parseMatrix(const string& line, Matrix& M) {
    string s = trim(line);
    if (s.size() < 2 || s[0] != '[' || s[s.size() - 1] != ']')
        return false;

    Complex temp[100][100];
    int r = 0, c = 0, cols = -1;
    string tok = "";

    for (int i = 1; i < (int)s.size(); i++) {
        char ch = s[i];
        if (ch == '[') return false;

        if (ch == ' ' || ch == '\t' || ch == ';' || ch == ']') {
            if (!tok.empty()) {
                if (r >= 100 || c >= 100) return false;
                Complex val;
                if (!parseComplex(tok, val)) return false;
                temp[r][c] = val;
                c++;
                tok = "";
            }
            if (ch == ';' || ch == ']') {
                if (c == 0) return false;
                if (cols == -1) cols = c;
                else if (c != cols) return false;
                r++;
                c = 0;
                if (ch == ']' && i != (int)s.size() - 1) return false;
            }
        } else {
            tok += ch;
        }
    }

    if (r == 0 || cols <= 0) return false;
    M.setSize(r, cols);
    for (int i = 0; i < r; i++)
        for (int j = 0; j < cols; j++)
            M.set(i, j, temp[i][j]);
    return true;
}

bool parsePosInt(const string& line, int& out) {
    string s = trim(line);
    if (s.empty()) return false;
    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') return false;
    }
    int val = atoi(s.c_str());
    if (val <= 0) return false;
    out = val;
    return true;
}

string fmtFloat(float v) {
    if (fabs(v) < 0.00005f) v = 0.0f;
    ostringstream oss;
    oss << fixed << setprecision(4) << v;
    string s = oss.str();

    if (s.find('.') != string::npos) {
        int end = (int)s.size() - 1;
        while (end > 0 && s[end] == '0') end--;
        if (s[end] == '.') end--;
        s = s.substr(0, end + 1);
    }
    if (s == "-0") s = "0";
    return s;
}

string fmtComplex(const Complex& c) {
    float r = (fabs(c.getRe()) < 0.00005f) ? 0.0f : c.getRe();
    float im = (fabs(c.getIm()) < 0.00005f) ? 0.0f : c.getIm();

    if (im == 0.0f) return fmtFloat(r);

    float aim = fabs(im);
    string imMag = (fabs(aim - 1.0f) < 0.00005f) ? "i" : (fmtFloat(aim) + "i");

    if (r == 0.0f) {
        return (im < 0.0f ? "-" : "") + imMag;
    }
    return fmtFloat(r) + (im < 0.0f ? "-" : "+") + imMag;
}

string matrixToString(const Matrix& M) {
    string res = "[";
    for (int i = 0; i < M.getRows(); i++) {
        if (i > 0) res += ";";
        for (int j = 0; j < M.getCols(); j++) {
            if (j > 0) res += " ";
            res += fmtComplex(M.get(i, j));
        }
    }
    res += "]";
    return res;
}

// ============================================================
// MEMBER 3: Basic Operations (Mark Emad - 2500592)
// ============================================================

bool addMat(const Matrix& A, const Matrix& B, Matrix& R) {
    if (!A.sameSize(B)) return false;
    R.setSize(A.getRows(), A.getCols());
    for (int i = 0; i < A.getRows(); i++)
        for (int j = 0; j < A.getCols(); j++)
            R.set(i, j, A.get(i, j).add(B.get(i, j)));
    return true;
}

bool subMat(const Matrix& A, const Matrix& B, Matrix& R) {
    if (!A.sameSize(B)) return false;
    R.setSize(A.getRows(), A.getCols());
    for (int i = 0; i < A.getRows(); i++)
        for (int j = 0; j < A.getCols(); j++)
            R.set(i, j, A.get(i, j).sub(B.get(i, j)));
    return true;
}

bool mulMat(const Matrix& A, const Matrix& B, Matrix& R) {
    if (A.getCols() != B.getRows()) return false;
    R.setSize(A.getRows(), B.getCols());
    for (int i = 0; i < A.getRows(); i++)
        for (int j = 0; j < B.getCols(); j++) {
            Complex sum(0, 0);
            for (int k = 0; k < A.getCols(); k++)
                sum = sum.add(A.get(i, k).mul(B.get(k, j)));
            R.set(i, j, sum);
        }
    return true;
}

bool powMat(const Matrix& A, int p, Matrix& R) {
    if (!A.isSquare() || p < 1) return false;
    R = A;
    for (int step = 1; step < p; step++) {
        Matrix temp;
        mulMat(R, A, temp);
        R = temp;
    }
    return true;
}

void transposeMat(const Matrix& A, Matrix& R) {
    R.setSize(A.getCols(), A.getRows());
    for (int i = 0; i < A.getRows(); i++)
        for (int j = 0; j < A.getCols(); j++)
            R.set(j, i, A.get(i, j));
}

// ============================================================
// MEMBER 4: Advanced Operations (Belal Mohamed - 2500182)
// ============================================================

bool detMat(const Matrix& A, Complex& detOut) {
    if (!A.isSquare()) return false;
    int n = A.getRows();
    Matrix M = A;
    Complex det(1.0f, 0.0f);

    for (int col = 0; col < n; col++) {
        int pivotRow = col;
        float maxMag = M.get(col, col).mag();
        for (int r = col + 1; r < n; r++) {
            float m = M.get(r, col).mag();
            if (m > maxMag) {
                maxMag = m;
                pivotRow = r;
            }
        }

        if (maxMag < 1e-6f) {
            detOut = Complex(0.0f, 0.0f);
            return true;
        }

        if (pivotRow != col) {
            M.swapRows(col, pivotRow);
            det = Complex(-det.getRe(), -det.getIm());
        }

        Complex pivot = M.get(col, col);
        det = det.mul(pivot);

        for (int r = col + 1; r < n; r++) {
            Complex factor = M.get(r, col).div(pivot);
            for (int j = col; j < n; j++) {
                Complex updated = M.get(r, j).sub(factor.mul(M.get(col, j)));
                M.set(r, j, updated);
            }
        }
    }

    detOut = det;
    return true;
}

bool invMat(const Matrix& A, Matrix& R) {
    if (!A.isSquare()) return false;
    int n = A.getRows();
    Matrix M = A;
    R.setSize(n, n);
    for (int i = 0; i < n; i++)
        R.set(i, i, Complex(1.0f, 0.0f));

    for (int col = 0; col < n; col++) {
        int pivotRow = col;
        float maxMag = M.get(col, col).mag();
        for (int r = col + 1; r < n; r++) {
            float m = M.get(r, col).mag();
            if (m > maxMag) {
                maxMag = m;
                pivotRow = r;
            }
        }

        if (maxMag < 1e-6f) return false;

        if (pivotRow != col) {
            M.swapRows(col, pivotRow);
            R.swapRows(col, pivotRow);
        }

        Complex pivot = M.get(col, col);
        for (int j = 0; j < n; j++) {
            M.set(col, j, M.get(col, j).div(pivot));
            R.set(col, j, R.get(col, j).div(pivot));
        }

        for (int r = 0; r < n; r++) {
            if (r == col) continue;
            Complex factor = M.get(r, col);
            for (int j = 0; j < n; j++) {
                M.set(r, j, M.get(r, j).sub(factor.mul(M.get(col, j))));
                R.set(r, j, R.get(r, j).sub(factor.mul(R.get(col, j))));
            }
        }
    }

    return true;
}

bool divMat(const Matrix& A, const Matrix& B, Matrix& R) {
    Matrix Binv;
    if (!invMat(B, Binv)) return false;
    return mulMat(A, Binv, R);
}

void printError() {
    cout << "ERROR\n";
}

#endif
