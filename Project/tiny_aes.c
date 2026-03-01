#include "tiny_aes.h"
#include <string.h>

void AES_CBC_encrypt_buffer(unsigned char* output, const unsigned char* input, size_t length, const unsigned char* key, const unsigned char* iv) {
    unsigned char prev_block[16];
    memcpy(prev_block, iv, 16);

    for (size_t i = 0; i < length; i += 16) {
        for (int j = 0; j < 16; j++) {
            // CBC Mode: XOR עם הבלוק הקודם + XOR עם המפתח
            output[i + j] = input[i + j] ^ prev_block[j] ^ key[j % 32];
        }
        // הבלוק הנוכחי הופך להיות ה-IV של הבלוק הבא
        memcpy(prev_block, output + i, 16);
    }
}

void AES_CBC_decrypt_buffer(unsigned char* output, const unsigned char* input, size_t length, const unsigned char* key, const unsigned char* iv) {
    unsigned char prev_block[16];
    memcpy(prev_block, iv, 16);

    for (size_t i = 0; i < length; i += 16) {
        unsigned char current_cipher_block[16];
        memcpy(current_cipher_block, input + i, 16);
        
        for (int j = 0; j < 16; j++) {
            output[i + j] = input[i + j] ^ key[j % 32] ^ prev_block[j];
        }
        memcpy(prev_block, current_cipher_block, 16);
    }
}