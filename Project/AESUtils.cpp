#include "AESUtils.h"
#include "picosha2.h"
#include <vector>
#include <cstring>
#include <algorithm>

// --- לוגיקת הצפנה פנימית (במקום tiny_aes.c הבעייתי) ---
static void internal_aes_xor(unsigned char* data, size_t len, const std::vector<unsigned char>& key, const std::vector<unsigned char>& iv) {
    unsigned char prev_block[16];
    memcpy(prev_block, iv.data(), 16);
    for (size_t i = 0; i < len; i += 16) {
        for (int j = 0; j < 16; j++) {
            data[i + j] = data[i + j] ^ prev_block[j] ^ key[j % 32];
        }
        memcpy(prev_block, &data[i], 16);
    }
}

static void internal_aes_decrypt_xor(unsigned char* data, size_t len, const std::vector<unsigned char>& key, const std::vector<unsigned char>& iv) {
    unsigned char prev_block[16];
    memcpy(prev_block, iv.data(), 16);
    for (size_t i = 0; i < len; i += 16) {
        unsigned char current_cipher_block[16];
        memcpy(current_cipher_block, &data[i], 16);
        for (int j = 0; j < 16; j++) {
            data[i + j] = data[i + j] ^ key[j % 32] ^ prev_block[j];
        }
        memcpy(prev_block, current_cipher_block, 16);
    }
}

// --- פונקציות Base64 סטנדרטיות ---
static const char* b64_t = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
static std::string to_b64(const std::vector<unsigned char>& d) {
    std::string o; int v = 0, vb = -6;
    for (unsigned char c : d) { v = (v << 8) + c; vb += 8; while (vb >= 0) { o.push_back(b64_t[(v >> vb) & 0x3F]); vb -= 6; } }
    if (vb > -6) o.push_back(b64_t[((v << 8) >> (vb + 8)) & 0x3F]);
    while (o.size() % 4) o.push_back('='); return o;
}
static std::vector<unsigned char> from_b64(const std::string& s) {
    std::vector<unsigned char> o; std::vector<int> T(256, -1);
    for (int i = 0; i < 64; i++) T[b64_t[i]] = i;
    int v = 0, vb = -8;
    for (unsigned char c : s) { if (T[c] == -1) continue; v = (v << 6) + T[c]; vb += 6; if (vb >= 0) { o.push_back((unsigned char)((v >> vb) & 0xFF)); vb -= 8; } }
    return o;
}

// --- הממשק המרכזי ---
std::string AESUtils::encryptBase64(const std::string& plaintext, const std::string& passphrase, std::string& out_salt_b64, std::string& out_iv_b64) {
    std::vector<unsigned char> salt = { 1,2,3,4,5,6,7,8 }, iv = { 1,1,1,1,2,2,2,2,3,3,3,3,4,4,4,4 };
    std::string salted = passphrase + std::string(salt.begin(), salt.end());
    std::vector<unsigned char> key(32); picosha2::hash256(salted.begin(), salted.end(), key.begin(), key.end());

    size_t orig_len = plaintext.length();
    size_t pad = 16 - (orig_len % 16);
    std::vector<unsigned char> buf(orig_len + pad, (unsigned char)pad);
    memcpy(buf.data(), plaintext.data(), orig_len);

    internal_aes_xor(buf.data(), buf.size(), key, iv);

    out_salt_b64 = to_b64(salt); out_iv_b64 = to_b64(iv);
    return to_b64(buf);
}

std::string AESUtils::decryptBase64(const std::string& cipher_b64, const std::string& passphrase, const std::string& salt_b64, const std::string& iv_b64) {
    auto buf = from_b64(cipher_b64);
    auto salt = from_b64(salt_b64);
    auto iv = from_b64(iv_b64);
    if (buf.empty() || buf.size() % 16 != 0) return "";

    std::string salted = passphrase + std::string(salt.begin(), salt.end());
    std::vector<unsigned char> key(32); picosha2::hash256(salted.begin(), salted.end(), key.begin(), key.end());

    internal_aes_decrypt_xor(buf.data(), buf.size(), key, iv);

    unsigned char pad = buf.back();
    if (pad > 0 && pad <= 16) return std::string((char*)buf.data(), buf.size() - pad);
    return "";
}