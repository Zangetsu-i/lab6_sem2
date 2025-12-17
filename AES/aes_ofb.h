#ifndef AES_OFB_H
#define AES_OFB_H

// Шифрование в режиме OFB
void AES_OFB_Encrypt(unsigned char* plaintext, unsigned char* ciphertext, 
                     int length, unsigned char* key, unsigned char* iv);

// Дешифрование в режиме OFB
void AES_OFB_Decrypt(unsigned char* ciphertext, unsigned char* plaintext, 
                     int length, unsigned char* key, unsigned char* iv);

#endif