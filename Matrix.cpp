#include "Matrix.h"

Matrix::Matrix() {
    R = 0;
    C = 0;
    m = nullptr;
}

// Генерація власного винятку (через new, щоб передати вказівник)
Matrix::Matrix(int r, int c) throw(InvalidMatrixSizeError*) {
    if (r <= 0 || c <= 0) {
        throw new InvalidMatrixSizeError("Помилка: Розміри матриці повинні бути більшими за 0!");
    }
    R = r;
    C = c;
    m = new int* [R];
    for (int i = 0; i < R; i++) {
        m[i] = new int[C];
        for (int j = 0; j < C; j++)
            m[i][j] = 0;
    }
}

Matrix::Matrix(const Matrix& other) {
    R = other.R;
    C = other.C;
    m = new int* [R];
    for (int i = 0; i < R; i++) {
        m[i] = new int[C];
        for (int j = 0; j < C; j++)
            m[i][j] = other.m[i][j];
    }
}

Matrix::~Matrix() {
    if (m != nullptr) {
        for (int i = 0; i < R; i++)
            delete[] m[i];
        delete[] m;
    }
}

Matrix& Matrix::operator = (const Matrix& other) {
    if (this != &other) {
        if (m != nullptr) {
            for (int i = 0; i < R; i++)
                delete[] m[i];
            delete[] m;
        }
        R = other.R;
        C = other.C;
        if (R > 0 && C > 0) {
            m = new int* [R];
            for (int i = 0; i < R; i++) {
                m[i] = new int[C];
                for (int j = 0; j < C; j++)
                    m[i][j] = other.m[i][j];
            }
        }
        else {
            m = nullptr;
        }
    }
    return *this;
}

Matrix& Matrix::operator ++ () {
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            m[i][j]++;
    return *this;
}

Matrix Matrix::operator ++ (int) {
    Matrix t(*this);
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            m[i][j]++;
    return t;
}

Matrix& Matrix::operator -- () {
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            m[i][j]--;
    return *this;
}

Matrix Matrix::operator -- (int) {
    Matrix t(*this);
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            m[i][j]--;
    return t;
}

Matrix::operator string() const {
    if (R == 0 || C == 0) return "Empty Matrix\n";
    stringstream ss;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++)
            ss << m[i][j] << "\t";
        ss << endl;
    }
    return ss.str();
}

// Генерація винятку-нащадка
Matrix operator + (const Matrix& a, const Matrix& b) throw(WrongDimensionsError) {
    if (a.R != b.R || a.C != b.C) {
        throw WrongDimensionsError("Неможливо додати: матриці мають різні розміри!");
    }
    Matrix t(a.R, a.C);
    for (int i = 0; i < a.R; i++)
        for (int j = 0; j < a.C; j++)
            t.m[i][j] = a.m[i][j] + b.m[i][j];
    return t;
}

Matrix operator - (const Matrix& a, const Matrix& b) throw(WrongDimensionsError) {
    if (a.R != b.R || a.C != b.C) {
        throw WrongDimensionsError("Неможливо відняти: матриці мають різні розміри!");
    }
    Matrix t(a.R, a.C);
    for (int i = 0; i < a.R; i++)
        for (int j = 0; j < a.C; j++)
            t.m[i][j] = a.m[i][j] - b.m[i][j];
    return t;
}

Matrix operator * (const Matrix& a, const Matrix& b) throw(WrongDimensionsError) {
    if (a.C != b.R) {
        throw WrongDimensionsError("Неможливо помножити: кількість стовпців першої матриці не дорівнює кількості рядків другої!");
    }
    Matrix t(a.R, b.C);
    for (int i = 0; i < a.R; i++) {
        for (int j = 0; j < b.C; j++) {
            t.m[i][j] = 0;
            for (int k = 0; k < a.C; k++)
                t.m[i][j] += a.m[i][k] * b.m[k][j];
        }
    }
    return t;
}

Matrix operator * (const Matrix& a, int k) {
    Matrix t(a.R, a.C);
    for (int i = 0; i < a.R; i++)
        for (int j = 0; j < a.C; j++)
            t.m[i][j] = a.m[i][j] * k;
    return t;
}

ostream& operator << (ostream& out, const Matrix& mat) {
    out << string(mat);
    return out;
}

istream& operator >> (istream& in, Matrix& mat) {
    int r, c;
    cout << "R = "; in >> r;
    cout << "C = "; in >> c;
    // Якщо ввели некоректні дані, конструктор згенерує виняток, 
    // який полетить далі в main
    mat = Matrix(r, c);
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            in >> mat.m[i][j];
    return in;
}