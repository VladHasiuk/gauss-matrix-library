#include <iostream>
#include <cmath>
#include <chrono>
#include <vector>
#include <algorithm>
#include "matrix.h"
#include "gauss.h"
#include "windows.h"

using namespace std;

int readSize() {
    int n;
    cout << "Розмір матриці n: ";
    while (!(cin >> n) || n <= 0 || n > 5000) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Введіть ціле число від 1 до 5000: ";
    }
    return n;
}

void doDeterminant() {
    int n = readSize();
    double** a = createMatrix(n, n);
    inputMatrix(a, n);
    double d;
    if (determinant(a, n, d)) cout << "Визначник = " << d << '\n';
    freeMatrix(a, n);
}

void doInverse() {
    int n = readSize();
    double** a = createMatrix(n, n);
    inputMatrix(a, n);
    double** inv = inverse(a, n);
    if (!inv) {
        cout << "Матриця вироджена, оберненої не існує.\n";
    } else {
        cout << "Обернена матриця:\n";
        printMatrix(inv, n, n);
        double** prod = multiplyMatrix(a, inv, n);
        cout << "Перевірка: max|A*A^-1 - E| = " << maxDiffFromIdentity(prod, n) << '\n';
        freeMatrix(prod, n);
        freeMatrix(inv, n);
    }
    freeMatrix(a, n);
}

// ---------- Автотести ----------
int passed = 0, failed = 0;
void check(bool cond, const char* name) {
    cout << (cond ? "[OK]   " : "[FAIL] ") << name << '\n';
    cond ? ++passed : ++failed;
}

void runTests() {
    passed = failed = 0;
    double d;

    // 1. Визначник 2x2: [[2,1],[5,3]] = 1
    double** a = createMatrix(2, 2);
    a[0][0] = 2; a[0][1] = 1; a[1][0] = 5; a[1][1] = 3;
    determinant(a, 2, d);
    check(fabs(d - 1.0) < 1e-9, "det 2x2 = 1");

    // 2. Обернена 2x2: [[3,-1],[-5,2]]
    double** inv = inverse(a, 2);
    check(inv && fabs(inv[0][0] - 3) < 1e-9 && fabs(inv[0][1] + 1) < 1e-9 &&
          fabs(inv[1][0] + 5) < 1e-9 && fabs(inv[1][1] - 2) < 1e-9, "inverse 2x2");
    freeMatrix(inv, 2);
    freeMatrix(a, 2);

    // 3. Визначник 3x3 = -5 (потребує перестановки рядків: a00 = 0)
    double** b = createMatrix(3, 3);
    double v[3][3] = {{0, 2, 3}, {4, 5, 6}, {7, 8, 10}};
    for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j) b[i][j] = v[i][j];
    determinant(b, 3, d);
    check(fabs(d - (-5.0)) < 1e-9, "det 3x3 з перестановкою рядків = -5");
    freeMatrix(b, 3);

    // 4. Вироджена матриця
    double** s = createMatrix(3, 3);
    double w[3][3] = {{1, 2, 3}, {2, 4, 6}, {7, 8, 9}};
    for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j) s[i][j] = w[i][j];
    determinant(s, 3, d);
    check(fabs(d) < 1e-9, "det вироджена = 0");
    double** si = inverse(s, 3);
    check(si == nullptr, "inverse вироджена = nullptr");
    freeMatrix(s, 3);

    // 5. Одинична матриця
    double** e = identityMatrix(4);
    determinant(e, 4, d);
    check(fabs(d - 1.0) < 1e-12, "det E = 1");
    freeMatrix(e, 4);

    // 6. A * A^-1 = E для випадкової матриці 50x50
    int n = 50;
    double** r = createMatrix(n, n);
    fillRandom(r, n, -10, 10);
    double** ri = inverse(r, n);
    bool ok = false;
    if (ri) {
        double** prod = multiplyMatrix(r, ri, n);
        ok = maxDiffFromIdentity(prod, n) < 1e-8;
        freeMatrix(prod, n);
    }
    check(ok, "A * A^-1 = E (випадкова 50x50)");
    freeMatrix(ri, n);
    freeMatrix(r, n);

    cout << "Пройдено: " << passed << ", провалено: " << failed << '\n';
}

// ---------- Заміри часу ----------
// Медіана з кількох повторів стабільніша за один запуск
double medianMs(vector<double> t) {
    sort(t.begin(), t.end());
    return t[t.size() / 2];
}

void runBenchmark() {
#ifdef NDEBUG
    cout << "Конфігурація: Release\n";
#else
    cout << "Конфігурація: Debug (для заміру перемкніть на Release!)\n";
#endif
    const int REPEATS = 5;
    int sizes[] = {100, 200, 400, 800};
    double prevDet = 0, prevInv = 0;

    cout << "n\tdet, мс\tx(до попер.)\tinverse, мс\tx(до попер.)\n";
    for (int n : sizes) {
        double** a = createMatrix(n, n);
        fillRandom(a, n, -10, 10);
        vector<double> tDet, tInv;

        for (int r = 0; r < REPEATS; ++r) {
            double d;
            auto t0 = chrono::high_resolution_clock::now();
            determinant(a, n, d);
            auto t1 = chrono::high_resolution_clock::now();
            double** inv = inverse(a, n);
            auto t2 = chrono::high_resolution_clock::now();
            freeMatrix(inv, n);
            tDet.push_back(chrono::duration<double, milli>(t1 - t0).count());
            tInv.push_back(chrono::duration<double, milli>(t2 - t1).count());
        }
        double md = medianMs(tDet), mi = medianMs(tInv);

        cout << n << '\t' << md << '\t';
        if (prevDet > 0) cout << md / prevDet; else cout << "-";
        cout << "\t\t" << mi << '\t';
        if (prevInv > 0) cout << mi / prevInv; else cout << "-";
        cout << '\n';

        prevDet = md; prevInv = mi;
        freeMatrix(a, n);
    }
}

int main() {
     SetConsoleOutputCP(65001);
  SetConsoleCP(65001);

  int choice;
    do {
        cout << "\n=== Метод Гаусса: визначник та обернена матриця ===\n"
                "1. Обчислити визначник\n"
                "2. Знайти обернену матрицю\n"
                "3. Автотести\n"
                "4. Заміри швидкодії\n"
                "0. Вихід\n> ";
        if (!(cin >> choice)) { cin.clear(); cin.ignore(10000, '\n'); choice = -1; }
        switch (choice) {
            case 1: doDeterminant(); break;
            case 2: doInverse(); break;
            case 3: runTests(); break;
            case 4: runBenchmark(); break;
            case 0: break;
            default: cout << "Невірний пункт меню.\n";
        }
    } while (choice != 0);
    return 0;
}
