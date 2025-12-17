#include <iostream>
#include <string>
#include <cstring>
#include "aes_ofb.h"
#include "utils.h"

using namespace std;

int main() {
    cout << "========================================" << endl;
    cout << "  AES-128 в режиме OFB (Вариант 1)" << endl;
    cout << "========================================" << endl << endl;
    
    // Исходный текст для шифрования
    string input;
    cout << "Введите текст для шифрования: ";
    
    int textLength = input.length();
    unsigned char* plaintext = new unsigned char[textLength];
    memcpy(plaintext, input.c_str(), textLength);
    
    // Выделение памяти для зашифрованного текста
    unsigned char* ciphertext = new unsigned char[textLength];
    unsigned char* decryptedtext = new unsigned char[textLength];
    
    // Генерация случайного ключа (128 бит = 16 байт)
    unsigned char key[16];
    GenerateRandomBytes(key, 16);
    
    // Генерация случайного вектора инициализации IV (128 бит = 16 байт)
    unsigned char iv[16];
    GenerateRandomBytes(iv, 16);
    
    cout << endl << "=== НАЧАЛЬНЫЕ ДАННЫЕ ===" << endl << endl;
    PrintText("Исходный текст: ", plaintext, textLength);
    cout << "Длина текста: " << textLength << " байт" << endl << endl;
    
    PrintHex("Ключ (Key):     ", key, 16);
    PrintHex("IV (Вектор):    ", iv, 16);
    
    // ========================================
    // Вариант 1а) Шифрование
    // ========================================
    cout << endl << "=== ШИФРОВАНИЕ (AES-128 OFB) ===" << endl << endl;
    
    AES_OFB_Encrypt(plaintext, ciphertext, textLength, key, iv);
    
    PrintHex("Зашифрованный текст: ", ciphertext, textLength);
    cout << endl;
    
    // Сохранение зашифрованного текста
    SaveToFile("encrypted.bin", ciphertext, textLength);
    SaveKeyAndIV("key_iv.bin", key, iv);
    
    // ========================================
    // Вариант 1б) Дешифрование
    // ========================================
    cout << endl << "=== ДЕШИФРОВАНИЕ (AES-128 OFB) ===" << endl << endl;
    
    AES_OFB_Decrypt(ciphertext, decryptedtext, textLength, key, iv);
    
    PrintText("Расшифрованный текст: ", decryptedtext, textLength);
    cout << endl;
    
    // Проверка корректности
    cout << "=== ПРОВЕРКА ===" << endl << endl;
    bool correct = true;
    for (int i = 0; i < textLength; i++) {
        if (plaintext[i] != decryptedtext[i]) {
            correct = false;
            break;
        }
    }
    
    if (correct) {
        cout << "✓ Дешифрование прошло успешно!" << endl;
        cout << "✓ Исходный и расшифрованный текст совпадают." << endl;
    } else {
        cout << "✗ Ошибка: тексты не совпадают!" << endl;
    }
    
    // Очистка памяти
    delete[] plaintext;
    delete[] ciphertext;
    delete[] decryptedtext;
    
    cout << endl << "========================================" << endl;
    cout << "Программа завершена." << endl;
    cout << "========================================" << endl;
    
    return 0;
}