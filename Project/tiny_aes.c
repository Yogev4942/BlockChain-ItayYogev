#include "tiny_aes.h"
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

/* Placeholder keystream-based "AES-like" for demo only.
   Replace with official tiny-AES-c implementation in real project. */

static void keystream_block(const unsigned char* key, const unsigned char* iv, unsigned int counter, unsigned char out[16]) {
    for (int i = 0; i < 16; i++) out[i] = (unsigned char)(key[i % 32] ^ iv[i % 16] ^ ((counter >> ((i % 4) * 8)) & 0xFF));
}

void AES_CBC_encrypt_buffer(unsigned char* output, const unsigned char* input, size_t length, const unsigned char* key, const unsigned char* iv) {
    // PKCS7 padding
    size_t pad = 16 - (length % 16);
    size_t total = length + pad;
    unsigned char* buffer = (unsigned char*)malloc(total);
    memcpy(buffer, input, length);
    for (size_t i = 0; i < pad; i++) buffer[length + i] = (unsigned char)pad;

    unsigned char prev[16]; memcpy(prev, iv, 16);
    unsigned int ctr = 0;
    for (size_t off = 0; off < total; off += 16) {
        unsigned char ks[16]; keystream_block(key, prev, ctr++, ks);
        for (int i = 0; i < 16; i++) {
            unsigned char x = buffer[off + i] ^ ks[i];
            output[off + i] = x;
        }
        memcpy(prev, output + off, 16);
    }
    free(buffer);
}

void AES_CBC_decrypt_buffer(unsigned char* output, const unsigned char* input, size_t length, const unsigned char* key, const unsigned char* iv) {
    unsigned char prev[16]; memcpy(prev, iv, 16);
    unsigned int ctr = 0;
    for (size_t off = 0; off < length; off += 16) {
        unsigned char ks[16]; keystream_block(key, prev, ctr++, ks);
        for (int i = 0; i < 16; i++) {
            unsigned char p = input[off + i] ^ ks[i];
            output[off + i] = p;
        }
        memcpy(prev, input + off, 16);
    }
    // Caller removes padding
}
