#include "AESUtils.h"
#include "picosha2.h"
#include <vector>
#include <cstring>
#include <iostream>

// --- פונקציות עזר ל-Base64 (העתקתי מהקוד שלך) ---
static const char* b64_table = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
static std::string to_b64(const std::vector<unsigned char>& data) {
    std::string out; int val = 0, valb = -6;
    for (unsigned char c : data) {
        val = (val << 8) + c; valb += 8;
        while (valb >= 0) { out.push_back(b64_table[(val >> valb) & 0x3F]); valb -= 6; }
    }
    if (valb > -6) out.push_back(b64_table[((val << 8) >> (valb + 8)) & 0x3F]);
    while (out.size() % 4) out.push_back('=');
    return out;
}

static std::vector<unsigned char> from_b64(const std::string& s) {
    std::vector<unsigned char> out; std::vector<int> T(256, -1);
    for (int i = 0; i < 64; i++) T[b64_table[i]] = i;
    int val = 0, valb = -8;
    for (unsigned char c : s) {
        if (T[c] == -1) continue;
        val = (val << 6) + T[c]; valb += 6;
        if (valb >= 0) { out.push_back((unsigned char)((val >> valb) & 0xFF)); valb -= 8; }
    }
    return out;
}

// --- זאת הפונקציה שחייבת להיות אחידה ---
static void process_xor(unsigned char* data, size_t len, const std::vector<unsigned char>& key, const std::vector<unsigned char>& iv, bool encrypt) {
    unsigned char prev_block[16];
    memcpy(prev_block, iv.data(), 16);

    for (size_t i = 0; i < len; i += 16) {
        unsigned char current_block[16];
        if (!encrypt) memcpy(current_block, data + i, 16); // שומרים את הבלוק המוצפן לפני הפענוח

        for (int j = 0; j < 16; j++) {
            if (encrypt) {
                data[i + j] = data[i + j] ^ prev_block[j] ^ key[j % 32];
            }
            else {
                // פענוח: סדר הפוך מדויק להצפנה
                data[i + j] = (data[i + j] ^ key[j % 32]) ^ prev_block[j];
            }
        }

        if (encrypt) memcpy(prev_block, data + i, 16);
        else memcpy(prev_block, current_block, 16);
    }
}

std::string AESUtils::encryptBase64(const std::string& plaintext, const std::string& passphrase, std::string& out_salt_b64, std::string& out_iv_b64) {
    std::vector<unsigned char> salt = { 1,2,3,4,5,6,7,8 }, iv = { 1,1,1,1,2,2,2,2,3,3,3,3,4,4,4,4 };
    std::string salted = passphrase + std::string(salt.begin(), salt.end());
    std::vector<unsigned char> key(32); picosha2::hash256(salted.begin(), salted.end(), key.begin(), key.end());

    size_t pad = 16 - (plaintext.length() % 16);
    std::vector<unsigned char> buf(plaintext.length() + pad, (unsigned char)pad);
    memcpy(buf.data(), plaintext.data(), plaintext.length());

    process_xor(buf.data(), buf.size(), key, iv, true); // True להצפנה

    out_salt_b64 = to_b64(salt); out_iv_b64 = to_b64(iv);
    return to_b64(buf);
}

std::string AESUtils::decryptBase64(const std::string& cipher_b64, const std::string& passphrase, const std::string& salt_b64, const std::string& iv_b64) {
    auto buf = from_b64(cipher_b64);
    auto salt = from_b64(salt_b64);
    std::vector<unsigned char> iv = { 1,1,1,1,2,2,2,2,3,3,3,3,4,4,4,4 };

    if (buf.empty() || buf.size() % 16 != 0) return "";

    std::string salted = passphrase + std::string(salt.begin(), salt.end());
    std::vector<unsigned char> key(32); picosha2::hash256(salted.begin(), salted.end(), key.begin(), key.end());

    process_xor(buf.data(), buf.size(), key, iv, false); // False לפענוח

    unsigned char pad = buf.back();
    if (pad > 0 && pad <= 16) {
        return std::string((char*)buf.data(), buf.size() - pad);
    }

    std::cout << "LOG: Decrypt failed, last byte is " << (int)pad << std::endl;
    return "";
}