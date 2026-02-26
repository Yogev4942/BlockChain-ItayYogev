#pragma once
#include <string>

// AESUtils
// Simple wrapper: encryptBase64 / decryptBase64
// Parameters:
//  - plaintext (string) and passphrase (string)
//  - outputs base64 cipher and also returns salt and iv (base64) by reference
class AESUtils { 
public:
    static std::string encryptBase64(const std::string& plaintext, const std::string& passphrase, std::string& out_salt_b64, std::string& out_iv_b64);
    static std::string decryptBase64(const std::string& cipher_b64, const std::string& passphrase, const std::string& salt_b64, const std::string& iv_b64);
};