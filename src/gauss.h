#pragma once
// Метод Гаусса з вибором головного елемента

// Обчислює визначник. Повертає false при некоректних вхідних даних (n <= 0, a == nullptr).
// Для виродженої матриці result = 0.
bool determinant(double** a, int n, double& result);

// Обернена матриця методом Гаусса–Жордана.
// Повертає новий масив n x n (звільняти через freeMatrix) або nullptr, якщо матриця вироджена.
double** inverse(double** a, int n);
