//Author: Nick Paslay
//Date: 11-12-25
//Sources: I used chatgpt a lot to debug. Chatgpt was used with creating constructors and fixing makefile

#include "Matrix.h"
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;

Matrix::Matrix() : N(0), data(nullptr) {} //default constructor that makes an empty matrix

Matrix::Matrix(int size) : N(size) { //constructor
    data = new int*[N]; //makign row pointers
    for (int i = 0; i < N; ++i) //for each row
        data[i] = new int[N](); // set to 0
}

Matrix::Matrix(const Matrix &m) {// copy constructor
    N = m.N;// copy the size 
    data = new int*[N]; //row pointers
    for (int i = 0; i < N; ++i) { //for each row
        data[i] = new int[N]; //make column pointers
        for (int j = 0; j < N; ++j) // for each column
            data[i][j] = m.data[i][j]; //copy the value 
    }
}

Matrix::~Matrix() { //destructor 
    for (int i = 0; i < N; ++i) // for eahc row 
        delete[] data[i]; //delete column pointers
    delete[] data; //delete row pointers
}

void Matrix::readFromFile(const string &filename) { //read from the file 
    ifstream fin(filename); //open file
    if (!fin) { //if no filename
        cerr << "Error: cannot open file.\n"; //print error message
        exit(1); //exit the program
    }
    fin >> N; //read size of matrix
    data = new int*[N]; //make row pointers
    for (int i = 0; i < N; ++i) //for each row 
        data[i] = new int[N]; //make column pointers

    for (int i = 0; i < N; ++i) // for each row 
        for (int j = 0; j < N; ++j) //and then for each column
            fin >> data[i][j];//read the value 
}

void Matrix::display() const { //displaying the matrix 
    for (int i = 0; i < N; ++i) { // for each row 
        for (int j = 0; j < N; ++j)// for each column
            cout << setw(5) << data[i][j]; //print the value 
        cout << endl; //new line after each row
    }
}

Matrix Matrix::operator+(const Matrix &rhs) const { //matrix addition function
    Matrix result(N); //new matrix to hold results
    for (int i = 0; i < N; ++i) //for each row
        for (int j = 0; j < N; ++j) //for each column
            result.data[i][j] = data[i][j] + rhs.data[i][j]; //add values
    return result; //return result
}

Matrix Matrix::operator*(const Matrix &rhs) const { //matrix multiplication function
    Matrix result(N); //new matrix to hold results
    for (int i = 0; i < N; ++i) //for each row
        for (int j = 0; j < N; ++j) //for each column
            for (int k = 0; k < N; ++k) //for each element in the row and column
                result.data[i][j] += data[i][k] * rhs.data[k][j]; //multiply and add to result
    return result;// return result
}

int Matrix::diagonalSum() const { //function to calculate sum of diagonals
    int mainDiag = 0, secDiag = 0; //variable to hold sums 
    for (int i = 0; i < N; ++i) { //for each row 
        mainDiag += data[i][i];//add main diagonal element
        secDiag  += data[i][N - 1 - i]; //add secondary diagonal element
    }
    return mainDiag + secDiag;// return sum
}

Matrix Matrix::swapRows(int r1, int r2) const {//function to swap rows
    Matrix temp(*this); //create copy
    if (r1 >= 0 && r2 >= 0 && r1 < N && r2 < N) { //check if valid row
        for (int j = 0; j < N; ++j) //for each column
            std::swap(temp.data[r1][j], temp.data[r2][j]); //swap values
    }
    return temp; //return matrix 
}

Matrix Matrix::swapCols(int c1, int c2) const { //function to swap columns 
    Matrix temp(*this); //create copy 
    if (c1 >= 0 && c2 >= 0 && c1 < N && c2 < N) { //check if valid column
        for (int i = 0; i < N; ++i) //for each row 
            std::swap(temp.data[i][c1], temp.data[i][c2]); // swap values
    }
    return temp; //return matrix 
}

void Matrix::updateValue(int r, int c, int val) { //function to update a value
    if (r >= 0 && r < N && c >= 0 && c < N)//check if valid row and column
        data[r][c] = val; //update value 
}

void Matrix::setValue(int row, int col, int val) {//setting a value 
    if (row >= 0 && row < N && col >= 0 && col < N)//check if valid
        data[row][col] = val; //set value
}