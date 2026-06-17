#pragma once
#include <iostream>
#include "Matrix.h"
#include "Utilities.h"

class MataMvidia {
private:
    int length;
    std::string name;
    std::string creator;
    Matrix* frames;
public:

    MataMvidia();
    MataMvidia(std::string name, std::string creator, const Matrix* frames, int length);
    MataMvidia(const MataMvidia& other);
    ~MataMvidia();

    MataMvidia operator=(const MataMvidia& other);
    Matrix& operator[](int i) ;
    MataMvidia& operator+=(MataMvidia& next) ;
    MataMvidia& operator+=(Matrix& frame) ;
    MataMvidia operator+(MataMvidia& next) ;

    friend std::ostream& operator<<(std::ostream& os, const MataMvidia movie);
    friend void swap(MataMvidia& m1, MataMvidia& m2);
};


