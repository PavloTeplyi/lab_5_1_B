#pragma once
#include <iostream>
#include <string>
#include <sstream>
#include <stdexcept> 

using namespace std;

// 1. ВЛАСНИЙ ВИНЯТОК (не успадкований від стандартних)

class InvalidMatrixSizeError {
private:
    string msg;
public:
    InvalidMatrixSizeError(const string& message) : msg(message) {}
    string what() const { return msg; }
};

// 2. ВИНЯТОК-НАЩАДОК ВІД СТАНДАРТНОГО

class WrongDimensionsError : public std::logic_error {
public:
    WrongDimensionsError(const string& message) : std::logic_error(message) {}
};


class Matrix {
private:
    int R, C;
    int** m;
public:
    Matrix();
    // Специфікація: викидає власний виняток (за вказівником)
    Matrix(int r, int c) throw(InvalidMatrixSizeError*);
    Matrix(const Matrix& other);
    ~Matrix();

    int GetR() { return R; }
    int GetC() { return C; }

    // Специфікація: викидає стандартний виняток (за значенням)
    int GetElm(int i, int j) throw(std::out_of_range) {
        if (i < 0 || i >= R || j < 0 || j >= C) {
            throw std::out_of_range("Індекс виходить за межі матриці!");
        }
        return m[i][j];
    }

    Matrix& operator = (const Matrix& other);
    operator string() const;

    Matrix& operator ++ ();
    Matrix operator ++ (int);
    Matrix& operator -- ();
    Matrix operator -- (int);

    // Специфікація: викидають виняток-нащадок (за посиланням)
    friend Matrix operator + (const Matrix& a, const Matrix& b) throw(WrongDimensionsError);
    friend Matrix operator - (const Matrix& a, const Matrix& b) throw(WrongDimensionsError);
    friend Matrix operator * (const Matrix& a, const Matrix& b) throw(WrongDimensionsError);
    friend Matrix operator * (const Matrix& a, int k);

    friend ostream& operator << (ostream& out, const Matrix& mat);
    friend istream& operator >> (istream& in, Matrix& mat);
};