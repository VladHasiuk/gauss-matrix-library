#include "matrix.h"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <random>

double** createMatrix(int rows, int cols) {
    double** m = new double*[rows];
    for (int i = 0; i < rows; ++i)
        m[i] = new double[cols]();          // () заповнює нулями
    return m;
}

void freeMatrix(double** m, int rows) {
    if (!m) return;
    for (int i = 0; i < rows; ++i) delete[] m[i];
    delete[] m;
}

double** copyMatrix(double** src, int rows, int cols) {
    double** c = createMatrix(rows, cols);
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            c[i][j] = src[i][j];
    return c;
}

double** identityMatrix(int n) {
    double** e = createMatrix(n, n);
    for (int i = 0; i < n; ++i) e[i][i] = 1.0;
    return e;
}

double** multiplyMatrix(double** a, double** b, int n) {
    double** c = createMatrix(n, n);
    for (int i = 0; i < n; ++i)
        for (int k = 0; k < n; ++k) {
            double t = a[i][k];
            for (int j = 0; j < n; ++j) c[i][j] += t * b[k][j];
        }
    return c;
}

void inputMatrix(double** m, int n) {
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) {
            std::cout << "a[" << i + 1 << "][" << j + 1 << "] = ";
            while (!(std::cin >> m[i][j])) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Помилка. Введіть число: ";
            }
        }
}

void printMatrix(double** m, int rows, int cols) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j)
            std::cout << std::setw(12) << std::setprecision(6) << m[i][j];
        std::cout << '\n';
    }
}

void fillRandom(double** m, int n, double lo, double hi) {
    static std::mt19937 gen(std::random_device{}());
    std::uniform_real_distribution<double> dist(lo, hi);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) m[i][j] = dist(gen);
}

double maxDiffFromIdentity(double** m, int n) {
    double mx = 0.0;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) {
            double e = (i == j) ? 1.0 : 0.0;
            mx = std::fmax(mx, std::fabs(m[i][j] - e));
        }
    return mx;
}
