#include "aes_constants.h"
#include "aes_core.h"
#include <cstring>

// Умножение в поле Галуа 
unsigned char gmul(unsigned char a, unsigned char b) 
{
    unsigned char p = 0;
    for (int i = 0; i < 8; i++) 
    {
        if (b & 1) 
            p ^= a;
        bool hi_bit = (a & 0x80);
        a <<= 1;
        if (hi_bit) 
            a ^= 0x1b;
        b >>= 1;
    }
    return p;
}

// SubBytes преобразование
void SubBytes(unsigned char state[4][4]) 
{
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            state[i][j] = sbox[state[i][j]];
}

// ShiftRows преобразование
void ShiftRows(unsigned char state[4][4]) 
{
    unsigned char temp;
    
    // Строка 1: циклический сдвиг влево на 1
    temp = state[1][0];
    state[1][0] = state[1][1];
    state[1][1] = state[1][2];
    state[1][2] = state[1][3];
    state[1][3] = temp;
    
    // Строка 2: циклический сдвиг влево на 2
    temp = state[2][0];
    state[2][0] = state[2][2];
    state[2][2] = temp;
    temp = state[2][1];
    state[2][1] = state[2][3];
    state[2][3] = temp;
    
    // Строка 3: циклический сдвиг влево на 3
    temp = state[3][3];
    state[3][3] = state[3][2];
    state[3][2] = state[3][1];
    state[3][1] = state[3][0];
    state[3][0] = temp;
}

// MixColumns преобразование
void MixColumns(unsigned char state[4][4]) 
{
    unsigned char temp[4];
    for (int i = 0; i < 4; i++) 
    {
        temp[0] = state[0][i];
        temp[1] = state[1][i];
        temp[2] = state[2][i];
        temp[3] = state[3][i];
        
        state[0][i] = gmul(temp[0], 2) ^ gmul(temp[1], 3) ^ temp[2] ^ temp[3];
        state[1][i] = temp[0] ^ gmul(temp[1], 2) ^ gmul(temp[2], 3) ^ temp[3];
        state[2][i] = temp[0] ^ temp[1] ^ gmul(temp[2], 2) ^ gmul(temp[3], 3);
        state[3][i] = gmul(temp[0], 3) ^ temp[1] ^ temp[2] ^ gmul(temp[3], 2);
    }
}

// AddRoundKey - XOR state с раундовым ключом
void AddRoundKey(unsigned char state[4][4], unsigned char* roundKey) 
{
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            state[i][j] ^= roundKey[i + 4 * j];
}

// SubWord для KeyExpansion
void SubWord(unsigned char* word) 
{
    for (int i = 0; i < 4; i++)
        word[i] = sbox[word[i]];
}

// RotWord для KeyExpansion
void RotWord(unsigned char* word) 
{
    unsigned char temp = word[0];
    word[0] = word[1];
    word[1] = word[2];
    word[2] = word[3];
    word[3] = temp;
}

// Генерация раундовых ключей (Key Expansion)
void KeyExpansion(unsigned char* key, unsigned char* roundKey) 
{
    unsigned char temp[4];
    int i = 0;
    
    // Копируем исходный ключ (первые 4 слова)
    while (i < 4) 
    {
        roundKey[i * 4] = key[i * 4];
        roundKey[i * 4 + 1] = key[i * 4 + 1];
        roundKey[i * 4 + 2] = key[i * 4 + 2];
        roundKey[i * 4 + 3] = key[i * 4 + 3];
        i++;
    }
    
    // Генерируем остальные раундовые ключи (44 слова всего для AES-128)
    while (i < 44) 
    {
        temp[0] = roundKey[(i - 1) * 4];
        temp[1] = roundKey[(i - 1) * 4 + 1];
        temp[2] = roundKey[(i - 1) * 4 + 2];
        temp[3] = roundKey[(i - 1) * 4 + 3];
        
        if (i % 4 == 0) 
        {
            RotWord(temp);
            SubWord(temp);
            temp[0] ^= Rcon[i / 4];
        }
        
        roundKey[i * 4] = roundKey[(i - 4) * 4] ^ temp[0];
        roundKey[i * 4 + 1] = roundKey[(i - 4) * 4 + 1] ^ temp[1];
        roundKey[i * 4 + 2] = roundKey[(i - 4) * 4 + 2] ^ temp[2];
        roundKey[i * 4 + 3] = roundKey[(i - 4) * 4 + 3] ^ temp[3];
        i++;
    }
}

// Шифрование одного блока AES-128
void AES_Encrypt_Block(unsigned char* input, unsigned char* output, unsigned char* roundKey) 
{
    unsigned char state[4][4];
    
    // Копируем входные данные в state (по столбцам)
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            state[i][j] = input[i + 4 * j];
    
    // Начальный AddRoundKey
    AddRoundKey(state, roundKey);
    
    // 9 раундов (для AES-128)
    for (int round = 1; round < 10; round++) 
    {
        SubBytes(state);
        ShiftRows(state);
        MixColumns(state);
        AddRoundKey(state, roundKey + round * 16);
    }
    
    // Последний 10-й раунд (без MixColumns)
    SubBytes(state);
    ShiftRows(state);
    AddRoundKey(state, roundKey + 10 * 16);
    
    // Копируем результат в output
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            output[i + 4 * j] = state[i][j];
}