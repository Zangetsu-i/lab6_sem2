#include "task2.h"

#include <iostream>
#include <vector>
#include <iomanip>
#include <cstdlib>
#include <climits>

static int sumOfDigits(int number) {
    int sum = 0;
    number = std::abs(number);
    while (number > 0) {
        sum += number % 10;
        number /= 10;
    }
    return sum;
}

void task2() {
    using namespace std;

    cout << "=== ЗАДАЧА 2 ===\n";
    cout << "Поиск строки с наименьшей суммой цифр элементов\n";
    cout << "================================================\n";

    int M, N;
    cout << "Введите количество строк M: ";
    cin >> M;
    cout << "Введите количество столбцов N: ";
    cin >> N;

    if (M <= 0 || N <= 0) {
        cout << "Ошибка: M и N должны быть положительными числами!\n";
        return;
    }

    vector<vector<int>> matrix(M, vector<int>(N));

    cout << "\nЗаполняем матрицу случайными числами от 1000 до 5000...\n";
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            matrix[i][j] = 1000 + rand() % 4001;
        }
    }

    cout << "\nСозданная матрица (" << M << "x" << N << "):\n";
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            cout << setw(6) << matrix[i][j] << " ";
        }
        cout << '\n';
    }

    int minSum = INT_MAX;
    int minRowIndex = -1;

    for (int i = 0; i < M; i++) {
        int rowSum = 0;
        for (int j = 0; j < N; j++) {
            rowSum += sumOfDigits(matrix[i][j]);
        }

        cout << "Строка " << i << ": сумма цифр = " << rowSum << '\n';

        if (rowSum < minSum) {
            minSum = rowSum;
            minRowIndex = i;
        }
    }

    cout << "\nРезультат:\n";
    cout << "Строка с наименьшей суммой цифр: " << minRowIndex << '\n';
    cout << "Сумма цифр в этой строке: " << minSum << '\n';

    cout << "Элементы этой строки: ";
    for (int j = 0; j < N; j++) cout << matrix[minRowIndex][j] << " ";
    cout << "\n\n";
}
