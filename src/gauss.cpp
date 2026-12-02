#include "gauss.h"
#include "matrix.h"
#include <cmath>
#include <utility>

static const double EPS = 1e-12;

bool determinant(double** a, int n, double& result) {
    if (!a || n <= 0) return false;

    double** m = copyMatrix(a, n, n);    // оригінал не змінюємо
    double det = 1.0;

    for (int k = 0; k < n; ++k) {
        int p = k;                        // пошук головного елемента
        for (int i = k + 1; i < n; ++i)
            if (std::fabs(m[i][k]) > std::fabs(m[p][k])) p = i;

        if (std::fabs(m[p][k]) < EPS) {   // вироджена матриця
            freeMatrix(m, n);
            result = 0.0;
            return true;
        }
        if (p != k) { std::swap(m[p], m[k]); det = -det; }  // обмін вказівників

        det *= m[k][k];
        for (int i = k + 1; i < n; ++i) {
            double f = m[i][k] / m[k][k];
            for (int j = k; j < n; ++j) m[i][j] -= f * m[k][j];
        }
    }
    freeMatrix(m, n);
    result = det;
    return true;
}

double** inverse(double** a, int n) {
    if (!a || n <= 0) return nullptr;

    double** m = createMatrix(n, 2 * n);  // розширена матриця [A | E]
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) m[i][j] = a[i][j];
        m[i][n + i] = 1.0;
    }

    for (int k = 0; k < n; ++k) {
        int p = k;
        for (int i = k + 1; i < n; ++i)
            if (std::fabs(m[i][k]) > std::fabs(m[p][k])) p = i;

        if (std::fabs(m[p][k]) < EPS) { freeMatrix(m, n); return nullptr; }
        std::swap(m[p], m[k]);

        double d = m[k][k];
        for (int j = 0; j < 2 * n; ++j) m[k][j] /= d;

        for (int i = 0; i < n; ++i) {
            if (i == k) continue;
            double f = m[i][k];
            if (f == 0.0) continue;
            for (int j = 0; j < 2 * n; ++j) m[i][j] -= f * m[k][j];
        }
    }

    double** inv = createMatrix(n, n);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) inv[i][j] = m[i][n + j];
    freeMatrix(m, n);
    return inv;
}
