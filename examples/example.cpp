#include <iostream>
#include "matrix.h"
#include "gauss.h"

int main() {
    const int n = 3;
    double data[3][3] = {{2, 5, 8}, {1, 0, 5}, {3, 6, 8}};

    double** a = createMatrix(n, n);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) a[i][j] = data[i][j];

    double det;
    if (determinant(a, n, det)) std::cout << "det = " << det << '\n';

    double** inv = inverse(a, n);          // nullptr, якщо матриця вироджена
    if (inv) {
        std::cout << "Обернена матриця:\n";
        printMatrix(inv, n, n);
        freeMatrix(inv, n);                // результат звільняє той, хто його отримав
    } else {
        std::cout << "Матриця вироджена, оберненої не існує.\n";
    }

    freeMatrix(a, n);
    return 0;
}
