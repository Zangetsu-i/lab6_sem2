#include "aes_core.h"
#include "aes_ofb.h"
#include <cstring>

// Шифрование в режиме OFB
void AES_OFB_Encrypt(unsigned char* plaintext, unsigned char* ciphertext, 
                     int length, unsigned char* key, unsigned char* iv) {
    unsigned char roundKey[176]; // 11 раундовых ключей * 16 байт
    unsigned char feedback[16];  // Вектор обратной связи
    unsigned char output[16];    // Выход блочного шифра
    
    // Генерация раундовых ключей
    KeyExpansion(key, roundKey);
    
    // Инициализация: feedback = IV
    memcpy(feedback, iv, 16);
    
    // Обработка блоков
    for (int i = 0; i < length; i += 16) {
        // Шифруем текущий feedback
        AES_Encrypt_Block(feedback, output, roundKey);
        
        // XOR с plaintext для получения ciphertext
        int blockSize = (length - i < 16) ? (length - i) : 16;
        for (int j = 0; j < blockSize; j++)
            ciphertext[i + j] = plaintext[i + j] ^ output[j];
        
        // Обновляем feedback для следующей итерации
        memcpy(feedback, output, 16);
    }
}

// Дешифрование в режиме OFB (идентично шифрованию)
void AES_OFB_Decrypt(unsigned char* ciphertext, unsigned char* plaintext, 
                     int length, unsigned char* key, unsigned char* iv) {
    // В режиме OFB дешифрование полностью идентично шифрованию
    AES_OFB_Encrypt(ciphertext, plaintext, length, key, iv);
}