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
    ~MataMvidia();

};


