#include "utils.h"
#include <iostream>
#include <iomanip>
#include <random>
#include <fstream>

using namespace std;

// Генерация случайных байтов
void GenerateRandomBytes(unsigned char* buffer, int length) {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(0, 255);
    
    for (int i = 0; i < length; i++)
        buffer[i] = dis(gen);
}

// Вывод байтов в шестнадцатеричном формате
void PrintHex(const char* label, unsigned char* data, int length) {
    cout << label;
    for (int i = 0; i < length; i++) {
        cout << hex << uppercase << setw(2) << setfill('0') << (int)data[i];
        if ((i + 1) % 16 == 0 && i != length - 1) 
            cout << endl << "    ";
        else if ((i + 1) % 4 == 0) 
            cout << " ";
    }
    cout << dec << endl;
}

void PrintText(const char* label, unsigned char* data, int length) {
    cout << label;
    // Просто выводим все байты как есть (поддержка UTF-8)
    for (int i = 0; i < length; i++) {
        cout << data[i];
    }
    cout << endl;
}

// Сохранение данных в файл
void SaveToFile(const char* filename, unsigned char* data, int length) {
    ofstream file(filename, ios::binary);
    if (file.is_open()) {
        file.write((char*)data, length);
        file.close();
        cout << "Данные сохранены в файл: " << filename << endl;
    } else {
        cout << "Ошибка при открытии файла для записи!" << endl;
    }
}

// Сохранение ключа и IV
void SaveKeyAndIV(const char* filename, unsigned char* key, unsigned char* iv) {
    ofstream file(filename, ios::binary);
    if (file.is_open()) {
        file.write((char*)key, 16);
        file.write((char*)iv, 16);
        file.close();
        cout << "Ключ и IV сохранены в файл: " << filename << endl;
    } else {
        cout << "Ошибка при открытии файла для записи!" << endl;
    }
}