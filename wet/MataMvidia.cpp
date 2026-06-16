#include "MataMvidia.h"
#include "Matrix.h"
#include "Utilities.h"
#include <iostream>

using namespace std;

MataMvidia::MataMvidia(std::string name, std::string creator, const Matrix* frames, int length) {
    this->name = name;
    this->creator = creator;
    this->length = length;
    this->frames = new Matrix[sizeof(Matrix*) * length];
    for (int i = 0; i < length; i++) {
        this->frames[i] = frames[i];
    }
}
