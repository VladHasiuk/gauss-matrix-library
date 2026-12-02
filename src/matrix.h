#pragma once
// Базові функції для роботи з динамічними матрицями (double**)

double** createMatrix(int rows, int cols);                 // виділення пам'яті (нулі)
void     freeMatrix(double** m, int rows);                 // звільнення пам'яті
double** copyMatrix(double** src, int rows, int cols);     // глибока копія
double** identityMatrix(int n);                            // одинична матриця
double** multiplyMatrix(double** a, double** b, int n);    // добуток квадратних матриць
void     inputMatrix(double** m, int n);                   // введення з клавіатури
void     printMatrix(double** m, int rows, int cols);      // виведення
void     fillRandom(double** m, int n, double lo, double hi); // випадкові значення
double   maxDiffFromIdentity(double** m, int n);           // max |m - E|
