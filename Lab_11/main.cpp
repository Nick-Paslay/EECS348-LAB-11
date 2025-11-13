#include "Matrix.h"
#include <fstream>
#include <iostream>
using namespace std;

int main() {
    string filename;
    cout << "Enter input filename: ";
    cin >> filename;

    ifstream fin(filename);
    if (!fin) {
        cerr << "Cannot open file.\n";
        return 1;
    }

    int N;
    fin >> N;
    Matrix A(N), B(N);

    // Fill matrix A
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j) {
            int val;
            fin >> val;
            A.setValue(i, j, val);
        }

    // Fill matrix B
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j) {
            int val;
            fin >> val;
            B.setValue(i, j, val);
        }

    cout << "\nMatrix A:\n";
    A.display();

    cout << "\nMatrix B:\n";
    B.display();

    cout << "\nA + B =\n";
    (A + B).display();

    cout << "\nA * B =\n";
    (A * B).display();

    cout << "\nDiagonal sum of A: " << A.diagonalSum() << endl;

    cout << "\nSwapped rows (0 and 1):\n";
    A.swapRows().display();

    cout << "\nSwapped cols (0 and 1):\n";
    A.swapCols().display();

    cout << "\nUpdate element [0][0] to 100:\n";
    A.updateValue();
    A.display();

    return 0;
}
