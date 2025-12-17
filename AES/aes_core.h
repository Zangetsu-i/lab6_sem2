#ifndef AES_CORE_H
#define AES_CORE_H

// Умножение в поле Галуа GF(2^8)
unsigned char gmul(unsigned char a, unsigned char b);

// Базовые преобразования AES
void SubBytes(unsigned char state[4][4]);
void ShiftRows(unsigned char state[4][4]);
void MixColumns(unsigned char state[4][4]);
void AddRoundKey(unsigned char state[4][4], unsigned char* roundKey);

// Вспомогательные функции для KeyExpansion
void SubWord(unsigned char* word);
void RotWord(unsigned char* word);

// Генерация раундовых ключей
void KeyExpansion(unsigned char* key, unsigned char* roundKey);

// Шифрование одного блока AES-128
void AES_Encrypt_Block(unsigned char* input, unsigned char* output, unsigned char* roundKey);

#endif