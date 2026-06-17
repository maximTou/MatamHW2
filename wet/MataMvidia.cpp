#include "MataMvidia.h"
#include "Matrix.h"
#include "Utilities.h"
#include <iostream>

using namespace std;

void copy_matrix_arr(int len, const Matrix* source, Matrix* target) {
    for (int i = 0; i < len; i++) {
        target[i] = source[i];
    }
}


MataMvidia::MataMvidia(std::string name, std::string creator, const Matrix* frames, const int length) {
    this->name = name;
    this->creator = creator;
    this->length = length;
    this->frames = new Matrix[sizeof(Matrix*) * length];
    copy_matrix_arr(length, frames, this->frames);
}

MataMvidia::MataMvidia() {
    name = "";
    creator = "";
    length = 0;
    frames = nullptr;
}

MataMvidia::MataMvidia(const MataMvidia &other) {
    name = other.name;
    creator = other.creator;
    length = other.length;
    if (other.frames != nullptr) {
        frames = new Matrix[sizeof(Matrix*) * length];
        copy_matrix_arr(length, other.frames, frames);
    } else {
        frames = nullptr;
    }
}

MataMvidia MataMvidia::operator=(const MataMvidia &other) {
    MataMvidia tmp(other);
    std::swap(*this, tmp);
    return *this;
}

MataMvidia::~MataMvidia() {
    if (frames != nullptr) {
        delete[] frames;
    }
}

Matrix& MataMvidia::operator[](int i)  {
    if (i < 0 || i >= length || frames == nullptr) {
        exitWithError(MatamErrorType::OutOfBounds);
    }
    return frames[i];
}
MataMvidia& MataMvidia::operator+=(MataMvidia &next)  {
    Matrix* n_frames = new Matrix[sizeof(Matrix) * (length + next.length)];
    copy_matrix_arr(length, frames, n_frames);
    copy_matrix_arr(next.length, next.frames, n_frames + length);
    length += next.length;
    Matrix* tmp = frames;
    frames = n_frames;
    delete[] tmp;
    return *this;
}

MataMvidia& MataMvidia::operator+=(Matrix &frame) {
    length += 1;
    Matrix* n_frames = new Matrix[sizeof(Matrix) * length];
    copy_matrix_arr(length - 1, frames, n_frames);
    n_frames[length - 1] = frame;
    Matrix* tmp = frames;
    frames = n_frames;
    delete[] tmp;
    return *this;
}

MataMvidia MataMvidia::operator+(MataMvidia &next)  {
    return (*this += next);
}

std::ostream &operator<<(std::ostream &os, const MataMvidia movie) {
    os << "Movie Name: " << movie.name << endl;
    os << "Author: " << movie .creator << endl;
    for (int i = 0; i < movie.length; i++) {
        os << "Frame " << i << ":" << endl;
        os << movie.frames[i] << endl;
    }

    os << "-----End of Movie-----" << endl;
    return os;
}


















