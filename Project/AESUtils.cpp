// AESUtils.cpp  (fixed)
#include "AESUtils.h"
#include "tiny_aes.h"
#include "picosha2.h"
#include <vector>
#include <random>
#include <cstring>
#include <sstream>
#include <iomanip>

// base64 helper functions (same as before)
static const char* b64_table = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
static std::string to_base64(const std::vector<unsigned char>& data) {
    std::string out;
    int val = 0, valb = -6;
    for (unsigned char c : data) {
        val = (val << 8) + c;
        valb += 8;
        while (valb >= 0) {
            out.push_back(b64_table[(val >> valb) & 0x3F]);
            valb -= 6;
        }
    }
    if (valb > -6) out.push_back(b64_table[((val << 8) >> (valb + 8)) & 0x3F]);
    while (out.size() % 4) out.push_back('=');
    return out;
}
static std::vector<unsigned char> from_base64(const std::string& s) {
    std::vector<int> T(256, -1);
    for (int i = 0; i < 64; i++) T[(unsigned char)b64_table[i]] = i;
    std::vector<unsigned char> out; int val = 0, valb = -8;
    for (unsigned char c : s) {
        if (T[c] == -1) break;
        val = (val << 6) + T[c];
        valb += 6;
        if (valb >= 0) { out.push_back((unsigned char)((val >> valb) & 0xFF)); valb -= 8; }
    }
    return out;
}

static std::vector<unsigned char> genRandom(size_t n) {
    std::random_device rd; std::mt19937 gen(rd()); std::uniform_int_distribution<int> dist(0, 255);
    std::vector<unsigned char> out(n);
    for (size_t i = 0; i < n; i++) out[i] = (unsigned char)dist(gen);
    return out;
}

// derive key: demo uses hash(pass||salt) -> 32 bytes
static std::vector<unsigned char> derive_key(const std::string& pass, const std::vector<unsigned char>& salt) {
    std::vector<unsigned char> data(pass.begin(), pass.end());
    data.insert(data.end(), salt.begin(), salt.end());
    std::string hex = picosha2::hash256_hex_string(std::string(data.begin(), data.end()));
    std::vector<unsigned char> key(32, 0);
    for (size_t i = 0; i < 32 && i * 2 + 1 < hex.size(); ++i) {
        std::string bytehex = hex.substr(i * 2, 2);
        key[i] = (unsigned char)strtoul(bytehex.c_str(), nullptr, 16);
    }
    return key;
}

std::string AESUtils::encryptBase64(const std::string& plaintext, const std::string& passphrase, std::string& out_salt_b64, std::string& out_iv_b64) {
    auto salt = genRandom(16);
    auto iv = genRandom(16);
    auto key = derive_key(passphrase, salt);

    // ORIGINAL length (without padding)
    size_t original_len = plaintext.size();

    // compute padding and total size to allocate output buffer correctly
    size_t pad = 16 - (original_len % 16);
    if (pad == 0) pad = 16;
    size_t total = original_len + pad;

    // prepare input buffer WITHOUT padding - AES_CBC_encrypt_buffer will apply padding internally
    std::vector<unsigned char> in(plaintext.begin(), plaintext.end());

    // allocate output buffer to the exact total size (after padding)
    std::vector<unsigned char> out(total);

    // call encrypt with original length (function will add padding itself)
    AES_CBC_encrypt_buffer(out.data(), in.data(), original_len, key.data(), iv.data());

    out_salt_b64 = to_base64(salt);
    out_iv_b64 = to_base64(iv);
    return to_base64(out);
}

std::string AESUtils::decryptBase64(const std::string& cipher_b64, const std::string& passphrase, const std::string& salt_b64, const std::string& iv_b64) {
    auto cipher = from_base64(cipher_b64);
    auto salt = from_base64(salt_b64);
    auto iv = from_base64(iv_b64);
    auto key = derive_key(passphrase, salt);

    if (cipher.empty()) return "";
    // cipher length must be multiple of 16
    if (cipher.size() % 16 != 0) return "";

    std::vector<unsigned char> out(cipher.size());
    AES_CBC_decrypt_buffer(out.data(), cipher.data(), cipher.size(), key.data(), iv.data());
    if (out.empty()) return "";
    unsigned char pad = out.back();
    if (pad >= 1 && pad <= 16) out.resize(out.size() - pad);
    else {
        // invalid padding -> return empty (or handle error)
        return "";
    }
    return std::string(out.begin(), out.end());
}
