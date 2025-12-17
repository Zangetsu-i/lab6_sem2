#include "task1.h"
#include "utils_random.h"

#include <iostream>
#include <vector>
#include <iomanip>

static void printMatrix(const std::vector<std::vector<double>>& matrix) {
    std::cout << std::fixed << std::setprecision(2);
    for (const auto& row : matrix) {
        for (double value : row) {
            std::cout << std::setw(8) << value << " ";
        }
        std::cout << '\n';
    }
}

void task1() {
    using namespace std;

    cout << "=== ЗАДАЧА 1 ===\n";
    cout << "Создание квадратной матрицы и ее левой верхней четверти\n";
    cout << "========================================================\n";

    int N;
    cout << "Введите четный размер матрицы N: ";
    cin >> N;

    if (N <= 0 || N % 2 != 0) {
        cout << "Ошибка: N должно быть четным положительным числом!\n";
        return;
    }

    vector<vector<double>> originalMatrix(N, vector<double>(N));

    cout << "\nЗаполняем матрицу случайными числами от 0.00 до 100.00...\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            originalMatrix[i][j] = randomDouble01_100();
        }
    }

    int quarterSize = N / 2;
    vector<vector<double>> quarterMatrix(quarterSize, vector<double>(quarterSize));
    for (int i = 0; i < quarterSize; i++) {
        for (int j = 0; j < quarterSize; j++) {
            quarterMatrix[i][j] = originalMatrix[i][j];
        }
    }

    cout << "\nИсходная матрица (" << N << "x" << N << "):\n";
    printMatrix(originalMatrix);

    cout << "\nЛевая верхняя четверть (" << quarterSize << "x" << quarterSize << "):\n";
    printMatrix(quarterMatrix);

    cout << '\n';
}