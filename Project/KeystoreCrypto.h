#pragma once
#include <string>
#include <vector>
#include "picosha2.h"

/// KeystoreCrypto
/// Simple keystore encryption utilities:
/// - PBKDF2-HMAC-SHA256 (derive key from passphrase + salt)
/// - AES-256-CBC encrypt/decrypt (using tiny AES C implementation)
///
/// NOTE: This file provides a minimal, self-contained implementation
/// suitable for a demo / POC. For production, use a vetted crypto library.
///
/// Public API:
///  - deriveKeyPBKDF2(passphrase, salt, iterations, outKey)
///  - encryptAES256_CBC(key32, iv16, plaintext, outCipher)
///  - decryptAES256_CBC(key32, iv16, cipher, outPlain)
///  - genRandomBytes(n)
std::vector<unsigned char> genRandomBytes(size_t n);

bool deriveKeyPBKDF2(const std::string& passphrase,
    const std::vector<unsigned char>& salt,
    int iterations,
    std::vector<unsigned char>& outKey32);

bool encryptAES256_CBC(const std::vector<unsigned char>& key32,
    const std::vector<unsigned char>& iv16,
    const std::vector<unsigned char>& plaintext,
    std::vector<unsigned char>& outCipher);

bool decryptAES256_CBC(const std::vector<unsigned char>& key32,
    const std::vector<unsigned char>& iv16,
    const std::vector<unsigned char>& cipher,
    std::vector<unsigned char>& outPlain);

// helper: base64 encode/decode (used by storage)
std::string bytesToBase64(const std::vector<unsigned char>& bin);
std::vector<unsigned char> base64ToBytes(const std::string& b64);
