#include "life.h"

#include <iostream>
#include <vector>
#include <cstdlib>   // rand, system
#include <ctime>     // time
#include <chrono>
#include <thread>

using namespace std;

const int WIDTH  = 40;
const int HEIGHT = 20;

const char ALIVE = 'O';
const char DEAD  = '.';

const int DELAY_MS = 200;

// Платформозависимая, но простая очистка экрана
static void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

static void clearField(vector<vector<int>>& a) {
    for (int x = 0; x < HEIGHT; x++) {
        for (int y = 0; y < WIDTH; y++) {
            a[x][y] = 0;
        }
    }
}

// Считаем живых соседей вокруг клетки (x, y), не выходя за границы поля
static int countLiveNeighbors(const vector<vector<int>>& a, int x, int y) {
    int cnt = 0;

    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) continue;

            int nx = x + dx;
            int ny = y + dy;

            if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH) {
                if (a[nx][ny] == 1) cnt++;
            }
        }
    }
    return cnt;
}

// Делаем следующий шаг по правилам B3/S23 [web:1]
static void nextGeneration(vector<vector<int>>& a) {
    vector<vector<int>> b = a; // b — новое поколение

    for (int x = 0; x < HEIGHT; x++) {
        for (int y = 0; y < WIDTH; y++) {
            int n = countLiveNeighbors(a, x, y);

            if (a[x][y] == 1) {
                // Живая клетка выживает при 2 или 3 соседях [web:1]
                if (n < 2 || n > 3) b[x][y] = 0;
            } else {
                // Мёртвая рождается при ровно 3 соседях [web:1]
                if (n == 3) b[x][y] = 1;
            }
        }
    }

    a = b;
}

static void draw(const vector<vector<int>>& a, int gen) {
    clearScreen();

    cout << "=== ИГРА 'ЖИЗНЬ' КОНВЕЯ ===\n";
    cout << "Поколение: " << gen << "\n";
    cout << "===========================\n\n";

    for (int x = 0; x < HEIGHT; x++) {
        for (int y = 0; y < WIDTH; y++) {
            cout << (a[x][y] ? ALIVE : DEAD);
        }
        cout << "\n";
    }

    cout << "\nОбновление каждые " << DELAY_MS << " мс. Ctrl+C для выхода.\n";
}

// “Пожиратель” (оставлен как в твоём примере — простая демонстрация устойчивой фигуры)
static void initEater(vector<vector<int>>& a) {
    clearField(a);

    int cx = HEIGHT / 2;
    int cy = WIDTH / 2;

    // Фигура в центре
    a[cx][cy] = 1;
    a[cx][cy + 1] = 1;
    a[cx][cy + 2] = 1;
    a[cx - 1][cy + 2] = 1;
    a[cx - 2][cy + 1] = 1;

    // “Что-то” рядом, чтобы было движение/столкновение
    a[cx + 5][cy - 10] = 1;
    a[cx + 6][cy - 11] = 1;
    a[cx + 6][cy - 10] = 1;
    a[cx + 6][cy - 9]  = 1;
    a[cx + 7][cy - 10] = 1;
}

static void initRandom(vector<vector<int>>& a, int densityPercent) {
    for (int x = 0; x < HEIGHT; x++) {
        for (int y = 0; y < WIDTH; y++) {
            int r = rand() % 100;
            a[x][y] = (r < densityPercent) ? 1 : 0;
        }
    }
}

void task3() {
    // seed для rand()
    srand((unsigned)time(nullptr));

    cout << "=== ЗАДАЧА 3 ===\n";
    cout << "Клеточный автомат 'Игра в жизнь' Конвея\n";
    cout << "=======================================\n";

    int choice;
    cout << "\nВыберите режим:\n";
    cout << "1. Демонстрация 'пожирателя'\n";
    cout << "2. Случайная колония\n";
    cout << "Ваш выбор: ";
    cin >> choice;

    vector<vector<int>> field(HEIGHT, vector<int>(WIDTH, 0));

    if (choice == 1) {
        initEater(field);
        cout << "\nЗапускаем демонстрацию...\n";
        this_thread::sleep_for(chrono::seconds(1));
    } else if (choice == 2) {
        initRandom(field, 25);
        cout << "\nЗапускаем случайную колонию...\n";
        this_thread::sleep_for(chrono::seconds(1));
    } else {
        cout << "\nНеверный выбор!\n";
        return;
    }

    int gen = 0;
    int maxGen = 100;

    while (gen < maxGen) {
        draw(field, gen);
        nextGeneration(field);
        gen++;

        this_thread::sleep_for(chrono::milliseconds(DELAY_MS));
    }

    cout << "\nСимуляция завершена после " << maxGen << " поколений.\n";
    cout << "Нажмите Enter для продолжения...";

    // после cin >> choice в буфере остаётся '\n', поэтому сначала ignore [web:26]
    cin.ignore();
    cin.get();
}
