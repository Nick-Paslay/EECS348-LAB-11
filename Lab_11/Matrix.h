#ifndef MATRIX_H
#define MATRIX_H

#include <string>

class Matrix {
private:
    int N;
    int **data;

public:
    Matrix();                    // default constructor
    Matrix(int size);            // parameterized constructor
    Matrix(const Matrix &m);     // copy constructor
    ~Matrix();                   // destructor

    void readFromFile(const std::string &filename);
    void display() const;

    Matrix operator+(const Matrix &rhs) const;   // matrix addition
    Matrix operator*(const Matrix &rhs) const;   // matrix multiplication

    int diagonalSum() const;
    Matrix swapRows(int r1 = 0, int r2 = 1) const;
    Matrix swapCols(int c1 = 0, int c2 = 1) const;
    void updateValue(int r = 0, int c = 0, int val = 100);
    void setValue(int row, int col, int val);     // 👈 added to safely assign values
};

#endif
