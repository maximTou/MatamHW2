#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>
#include "Utilities.h"

class Matrix {
private:
    int row_n;
    int col_m;
    int* arr;
public:

    Matrix();
    Matrix(int n, int m, int val = 0);
    Matrix(const Matrix& other);
    ~Matrix();
    Matrix& operator=(const Matrix& other);
    int& operator()(int i, int j);
    const int& operator()(int i, int j) const;
    Matrix operator+(const Matrix& other) const;
    Matrix operator-(const Matrix& other) const;
    Matrix operator*(const Matrix& other) const;
    Matrix& operator+=(const Matrix& other);
    Matrix& operator-=(const Matrix& other);
    Matrix& operator*=(const Matrix& other);
    Matrix operator-() const;
    Matrix operator*(int scalar) const;
    Matrix& operator*=(int scalar);
    bool operator==(const Matrix& other) const;
    bool operator!=(const Matrix& other) const;

    Matrix rotateClockwise() const;

    Matrix rotateCounterClockwise() const;

    Matrix transpose() const;

    static double CalcFrobeniusNorm(const Matrix& mat);

    static int CalcDeterminant(const Matrix& mat);

    friend std::ostream& operator<<(std::ostream& os, const Matrix& mat);
};

Matrix operator*(int scalar, const Matrix& mat);

#endif