#ifndef TINY_AES_H
#define TINY_AES_H
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

	void AES_CBC_encrypt_buffer(unsigned char* output, const unsigned char* input, size_t length, const unsigned char* key, const unsigned char* iv);
	void AES_CBC_decrypt_buffer(unsigned char* output, const unsigned char* input, size_t length, const unsigned char* key, const unsigned char* iv);

#ifdef __cplusplus
}
#endif
#endif
