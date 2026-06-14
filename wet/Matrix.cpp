
#include "Matrix.h"
// סעיף 4.3.2
Matrix::Matrix() {
    row_n = 0;
    col_m = 0;
    arr = nullptr;
}
Matrix::Matrix(int n, int m, int val) {
    row_n = n;
    col_m = m;
    if (row_n == 0 || col_m == 0) {
        arr = nullptr;
    } else {
        arr = new int[row_n * col_m];
        for (int i = 0; i < row_n * col_m; i++) {
            arr[i] = val;
        }
    }
}
// סעיף 4.3.3
Matrix::Matrix(const Matrix& other) {
    row_n = other.row_n;
    col_m = other.col_m;
    if (other.arr == nullptr) {
        arr = nullptr;
    } else {
        arr = new int[row_n * col_m];
        for (int i = 0; i < row_n * col_m; i++) {
            arr[i] = other.arr[i];
        }
    }
}
Matrix::~Matrix() {
    if (arr != nullptr) {
        delete[] arr;
    }
}

Matrix& Matrix::operator=(const Matrix& other) {
    if (this == &other) {
        return *this;
    }
    if (arr != nullptr) {
        delete[] arr;
    }
    row_n = other.row_n;
    col_m = other.col_m;
    if (other.arr == nullptr) {
        arr = nullptr;
    } else {
        arr = new int[row_n * col_m];
        for (int i = 0; i < row_n * col_m; i++) {
            arr[i] = other.arr[i];
        }
    }
    return *this;
}
// סעיף 4.3.4
int& Matrix::operator()(int i, int j) {
    if (i < 0 || i >= row_n || j < 0 || j >= col_m) {
        exitWithError(MatamErrorType::OutOfBounds);
    }
    return arr[i * col_m + j];
}

const int& Matrix::operator()(int i, int j) const {
    if (i < 0 || i >= row_n || j < 0 || j >= col_m) {
        exitWithError(MatamErrorType::OutOfBounds);
    }
    return arr[i * col_m + j];
}
// סעיף 4.3.5
std::ostream& operator<<(std::ostream& os, const Matrix& mat) {
    for (int i = 0; i < mat.row_n; i++) {
        for (int j = 0; j < mat.col_m; j++) {
            os << "|" << mat.arr[i * mat.col_m + j];
        }
        os << "|\n";
    }
    return os;
}
// סעיף 4.3.6
Matrix Matrix::operator+(const Matrix& other) const {
    if (row_n != other.row_n || col_m != other.col_m) {
        exitWithError(MatamErrorType::UnmatchedSizes);
    }
    Matrix res(row_n, col_m);
    for (int i = 0; i < row_n * col_m; i++) {
        res.arr[i] = arr[i] + other.arr[i];
    }
    return res;
}

Matrix Matrix::operator-(const Matrix& other) const {
    if (row_n != other.row_n || col_m != other.col_m) {
        exitWithError(MatamErrorType::UnmatchedSizes);
    }
    Matrix res(row_n, col_m);
    for (int i = 0; i < row_n * col_m; i++) {
        res.arr[i] = arr[i] - other.arr[i];
    }
    return res;
}
Matrix Matrix::operator*(const Matrix& other) const {
    if (col_m != other.row_n) {
        exitWithError(MatamErrorType::UnmatchedSizes);
    }
    Matrix res(row_n, other.col_m, 0);
    for (int i = 0; i < row_n; i++) {
        for (int j = 0; j < other.col_m; j++) {
            int sum = 0;
            for (int k = 0; k < col_m; k++) {
                sum += arr[i * col_m + k] * other.arr[k * other.col_m + j];
            }
            res.arr[i * other.col_m + j] = sum;
        }
    }
    return res;
}
Matrix& Matrix::operator+=(const Matrix& other) {
    if (row_n != other.row_n || col_m != other.col_m) {
        exitWithError(MatamErrorType::UnmatchedSizes);
    }
    for (int i = 0; i < row_n * col_m; i++) {
        arr[i] += other.arr[i];
    }
    return *this;
}

Matrix& Matrix::operator-=(const Matrix& other) {
    if (row_n != other.row_n || col_m != other.col_m) {
        exitWithError(MatamErrorType::UnmatchedSizes);
    }
    for (int i = 0; i < row_n * col_m; i++) {
        arr[i] -= other.arr[i];
    }
    return *this;
}

Matrix Matrix::operator-() const {
    Matrix res(row_n, col_m);
    for (int i = 0; i < row_n * col_m; i++) {
        res.arr[i] = -arr[i];
    }
    return res;
}

Matrix Matrix::operator*(int scalar) const {
    Matrix res(row_n, col_m);
    for (int i = 0; i < row_n * col_m; i++) {
        res.arr[i] = arr[i] * scalar;
    }
    return res;
}

Matrix& Matrix::operator*=(int scalar) {
    for (int i = 0; i < row_n * col_m; i++) {
        arr[i] *= scalar;
    }
    return *this;
}

Matrix operator*(int scalar, const Matrix& mat) {
    return mat * scalar;
}

Matrix& Matrix::operator*=(const Matrix& other) {
    if (col_m != other.row_n) {
        exitWithError(MatamErrorType::UnmatchedSizes);
    }
    *this = *this * other;
    return *this;
}
// סעיף 4.3.7
bool Matrix::operator==(const Matrix& other) const {
    if (row_n != other.row_n || col_m != other.col_m) {
        return false;
    }
    for (int i = 0; i < row_n * col_m; i++) {
        if (arr[i] != other.arr[i]) {
            return false;
        }
    }
    return true;
}

bool Matrix::operator!=(const Matrix& other) const {
    return !(*this == other);
}
// סעיף 4.3.8
Matrix Matrix::rotateClockwise() const {
    Matrix res(col_m, row_n);
    for (int i = 0; i < row_n; i++) {
        for (int j = 0; j < col_m; j++) {
            int new_i = j;
            int new_j = row_n - 1 - i;
            res.arr[new_i * row_n + new_j] = arr[i * col_m + j];
        }
    }
    return res;
}

Matrix Matrix::rotateCounterClockwise() const {
    Matrix res(col_m, row_n);
    for (int i = 0; i < row_n; i++) {
        for (int j = 0; j < col_m; j++) {
            int new_i = col_m - 1 - j;
            int new_j = i;
            res.arr[new_i * row_n + new_j] = arr[i * col_m + j];
        }
    }
    return res;
}
// סעיף 4.3.9
Matrix Matrix::transpose() const {
    Matrix res(col_m, row_n);
    for (int i = 0; i < row_n; i++) {
        for (int j = 0; j < col_m; j++) {
            res.arr[j * row_n + i] = arr[i * col_m + j];
        }
    }
    return res;
}


