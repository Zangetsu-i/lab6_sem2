#include "slae_task.h"

#include <iostream>
#include <vector>
#include <cmath>      // fabs, std::isfinite
#include <iomanip>
#include <algorithm>

using namespace std;

//функция для вывода решения
static void printVector(const vector<double>& x, const string& title) 
{
    cout << title << ": ";
    cout << fixed << setprecision(6) << "(";
    for (int i = 0; i < (int)x.size(); i++) 
    {
        cout << x[i];
        if (i + 1 < (int)x.size()) 
            cout << ", ";
    }
    cout << ")\n";
}
//функция для вывода системы уравнений
static void printSystem(const vector<vector<double>>& A, const vector<double>& b) 
{
    cout << fixed << setprecision(4);
    for (int i = 0; i < (int)A.size(); i++) 
    {
        cout << "| ";
        for (int j = 0; j < (int)A.size(); j++) 
        {
            cout << setw(9) << A[i][j] << " ";
        }
        cout << "| = " << setw(9) << b[i] << "\n";
    }
    cout << fixed << setprecision(6);
}

static void checkResidual(const vector<vector<double>>& A, const vector<double>& b, const vector<double>& x) 
{
    cout << "\nПроверка (невязка |A*x - b|):\n";
    for (int i = 0; i < (int)A.size(); i++) 
    {
        double s = 0.0;
        for (int j = 0; j < (int)A.size(); j++) 
            s += A[i][j] * x[j];
        cout << "eq" << (i + 1) << ": " << scientific << fabs(s - b[i]) << "\n";
    }
    cout << fixed;
}

// Гаусс с выбором главного элемента по столбцу
static vector<double> gauss(vector<vector<double>> A, vector<double> b) 
{
    int n = (int)A.size();

    for (int k = 0; k < n; k++) 
    {
        int best = k;
        for (int i = k + 1; i < n; i++) 
        {
            if (fabs(A[i][k]) > fabs(A[best][k])) 
                best = i;
        }

        swap(A[k], A[best]);
        swap(b[k], b[best]);

        if (fabs(A[k][k]) < 1e-12) 
        {
            cout << "Ошибка: главный элемент почти 0 (система может быть вырожденной).\n";
            return vector<double>(n, 0.0);
        }

        for (int i = k + 1; i < n; i++) 
        {
            double m = A[i][k] / A[k][k];
            for (int j = k; j < n; j++) 
                A[i][j] -= m * A[k][j];
            b[i] -= m * b[k];
        }
    }

    vector<double> x(n, 0.0);
    for (int i = n - 1; i >= 0; i--) 
    {
        double sum = 0.0;
        for (int j = i + 1; j < n; j++) 
            sum += A[i][j] * x[j];
        x[i] = (b[i] - sum) / A[i][i];
    }
    return x;
}

// ЗЕЙДЕЛЬ 
static bool isDiagonallyDominant(const vector<vector<double>>& A) 
{
    int n = (int)A.size();
    for (int i = 0; i < n; i++) 
    {
        double diag = fabs(A[i][i]);
        double sum = 0.0;
        for (int j = 0; j < n; j++) 
        {
            if (j == i) 
                continue;
            sum += fabs(A[i][j]);
        }
        if (diag <= sum) 
            return false;
    }
    return true;
}


static void prepareForSeidel(vector<vector<double>>& A, vector<double>& b) 
{
    int n = (int)A.size();

    for (int col = 0; col < n; col++) 
    {
        int bestRow = col;
        double bestVal = fabs(A[col][col]);

        for (int r = col; r < n; r++) 
        {
            if (fabs(A[r][col]) > bestVal) 
            {
                bestVal = fabs(A[r][col]);
                bestRow = r;
            }
        }

        if (bestRow != col) 
        {
            swap(A[col], A[bestRow]);
            swap(b[col], b[bestRow]);
        }
    }
}

static vector<double> seidelSafe(const vector<vector<double>>& A, const vector<double>& b, double eps, int maxIt, bool& ok) 
{
    int n = (int)A.size();
    vector<double> x(n, 0.0);
    ok = true;

    // нельзя делить на 0 на диагонали (иначе будет inf)
    for (int i = 0; i < n; i++) 
    {
        if (fabs(A[i][i]) < 1e-12) 
        {
            ok = false;
            return x;
        }
    }

    for (int it = 0; it < maxIt; it++) 
    {
        vector<double> old = x;

        for (int i = 0; i < n; i++) 
        {
            double sum = 0.0;
            for (int j = 0; j < n; j++) 
            {
                if (j == i) 
                    continue;
                sum += A[i][j] * x[j]; 
            }

            x[i] = (b[i] - sum) / A[i][i];

            // ловим inf
            if (!std::isfinite(x[i])) 
            {
                ok = false;
                return x;
            }
        }

        double err = 0.0;
        for (int i = 0; i < n; i++) 
            err = max(err, fabs(x[i] - old[i]));
        if (err < eps) return x;
    }

    ok = false; // не сошлось за maxIt
    return x;
}

void taskSlae() 
{
    cout << "=== Задача СЛАУ: Гаусс + Зейдель ===\n";

    // Вариант 12
    double M = 0.87;
    double N = -0.19;
    double P = 1.08;

    vector<vector<double>> A = {
        {M,     -0.04,  0.21, -18.0},
        {0.25,  -1.23,  N,    -0.09},
        {-0.21,  N,     0.8,  -0.13},
        {0.15,  -1.31,  0.06,  P}
    };
    vector<double> b = {-1.24, P, 2.56, M};

    cout << "\nСистема:\n";
    printSystem(A, b);

    cout << "\n--- Решение (Гаусс) ---\n";
    vector<double> xG = gauss(A, b);
    printVector(xG, "x (Gauss)");
    checkResidual(A, b, xG);

    cout << "\n--- Решение (Зейдель) ---\n";
    double eps = 1e-3;

    // Для Зейделя используем копии, потому что можем переставлять строки
    vector<vector<double>> A2 = A;
    vector<double> b2 = b;

    prepareForSeidel(A2, b2);

    if (!isDiagonallyDominant(A2)) 
    {
        cout << "Не удалось получить диагональное преобладание перестановкой строк.\n";
        cout << "Метод Зейделя может расходиться, поэтому результат не выводится.\n";
        cout << "(Решение корректно найдено методом Гаусса.)\n";
    } 
    else 
    {
        bool ok;
        vector<double> xS = seidelSafe(A2, b2, eps, 1000, ok);

        if (!ok) 
        {
            cout << "Метод Зейделя не сошёлся (или получились NaN/inf).\n";
            cout << "(Решение корректно найдено методом Гаусса.)\n";
        }
        else
        {
            printVector(xS, "x (Seidel)");
            checkResidual(A2, b2, xS);
        }
    }
}