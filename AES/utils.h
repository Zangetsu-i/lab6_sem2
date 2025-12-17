#ifndef UTILS_H
#define UTILS_H

// Генерация случайных байтов
void GenerateRandomBytes(unsigned char* buffer, int length);

// Вывод байтов в шестнадцатеричном формате
void PrintHex(const char* label, unsigned char* data, int length);

// Вывод текста
void PrintText(const char* label, unsigned char* data, int length);

// Сохранение данных в файл
void SaveToFile(const char* filename, unsigned char* data, int length);

// Сохранение ключа и IV
void SaveKeyAndIV(const char* filename, unsigned char* key, unsigned char* iv);

#endif