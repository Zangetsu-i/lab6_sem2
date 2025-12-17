#include <iostream>
#include <cstdlib>
#include <ctime>

#include "task1.h"
#include "task2.h"
#include "life.h"

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr))); // сеять 1 раз на запуск [web:11]

    int choice;
    do {
        std::cout << "========================================\n";
        std::cout << "           ГЛАВНОЕ МЕНЮ\n";
        std::cout << "========================================\n";
        std::cout << "1. Задача 1: Матрица и ее четверть\n";
        std::cout << "2. Задача 2: Сумма цифр в матрице\n";
        std::cout << "3. Задача 3: Игра в жизнь Конвея\n";
        std::cout << "0. Выход\n";
        std::cout << "========================================\n";
        std::cout << "Ваш выбор: ";
        std::cin >> choice;

        switch (choice) {
            case 1: task1(); break;
            case 2: task2(); break;
            case 3: task3(); break;
            case 0: std::cout << "Выход из программы...\n"; break;
            default: std::cout << "Неверный выбор! Попробуйте снова.\n";
        }
    } while (choice != 0);

    return 0;
}
