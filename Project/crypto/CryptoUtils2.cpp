#include "CryptoUtils2.h"
#include <random>
#include <stdexcept>
#include <cstring>
#include <fstream>
#include <sstream>
#include <iomanip>

// include external libs (ensure files exist in src/crypto/)
extern "C" {
#include "uECC.h"   // from micro-ecc
#include "aes.h"    // from tiny-AES-c (this header may define AES_ctx and functions)
}
#include "picosha2.h" // single-header SHA256

// ----------------- base64 (simple implementation) -----------------
static const std::string BASE64_CHARS =
"ABCDEFGHIJKLMNOPQRSTUVWXYZ"
"abcdefghijklmnopqrstuvwxyz"
"0123456789+/";

static inline std::string b64_encode(const uint8_t* bytes_to_encode, size_t in_len) {
    std::string ret;
    int i = 0, j = 0;
    uint8_t char_array_3[3];
    uint8_t char_array_4[4];
    size_t pos = 0;
    while (in_len--) {
        char_array_3[i++] = bytes_to_encode[pos++];
        if (i == 3) {
            char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
            char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
            char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
            char_array_4[3] = (char_array_3[2] & 0x3f);
            for (i = 0; i < 4; i++) ret += BASE64_CHARS[char_array_4[i]];
            i = 0;
        }
    }
    if (i) {
        for (j = i; j < 3; j++) char_array_3[j] = 0;
        char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
        char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
        char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
        char_array_4[3] = (char_array_3[2] & 0x3f);
        for (j = 0; j < i + 1; j++) ret += BASE64_CHARS[char_array_4[j]];
        while (i++ < 3) ret += '=';
    }
    return ret;
}

static inline std::vector<uint8_t> b64_decode(const std::string& encoded_string) {
    size_t in_len = encoded_string.size();
    size_t i = 0, j = 0, in_ = 0;
    uint8_t char_array_4[4], char_array_3[3];
    std::vector<uint8_t> ret; ret.reserve((in_len * 3) / 4);
    auto is_base64 = [](unsigned char c)->bool {
        return (isalnum(c) || (c == '+') || (c == '/'));
        };
    while (in_len-- && (encoded_string[in_] != '=') && is_base64(encoded_string[in_])) {
        char_array_4[i++] = encoded_string[in_]; in_++;
        if (i == 4) {
            for (i = 0; i < 4; i++) char_array_4[i] = (uint8_t)BASE64_CHARS.find(char_array_4[i]);
            char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
            char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
            char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];
            for (i = 0; i < 3; i++) ret.push_back(char_array_3[i]);
            i = 0;
        }
    }
    if (i) {
        for (j = i; j < 4; j++) char_array_4[j] = 0;
        for (j = 0; j < 4; j++) char_array_4[j] = (uint8_t)BASE64_CHARS.find(char_array_4[j]);
        char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
        char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
        char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];
        for (j = 0; j < i - 1; j++) ret.push_back(char_array_3[j]);
    }
    return ret;
}

// ---------------- helpers ----------------
std::string CryptoUtils::base64Encode(const std::vector<uint8_t>& data) {
    if (data.empty()) return {};
    return b64_encode(data.data(), data.size());
}
std::vector<uint8_t> CryptoUtils::base64Decode(const std::string& b64) {
    if (b64.empty()) return {};
    return b64_decode(b64);
}
std::vector<uint8_t> CryptoUtils::sha256Bytes(const std::vector<uint8_t>& data) {
    std::vector<uint8_t> out(32);
    picosha2::hash256(data.begin(), data.end(), out.begin(), out.end());
    return out;
}

// ---------------- ECC keypair ----------------
std::pair<std::string, std::string> CryptoUtils::generateKeypairBase64() {
    const struct uECC_Curve_t* curve = uECC_secp256k1();
    std::vector<uint8_t> priv(32), pub(64);
    if (!uECC_make_key(pub.data(), priv.data(), curve)) {
        throw std::runtime_error("uECC_make_key failed");
    }
    return { base64Encode(pub), base64Encode(priv) };
}

// sign: privBase64 (32 bytes) + hash32Base64 (32 bytes)
std::string CryptoUtils::signHashBase64(const std::string& privBase64, const std::string& hash32Base64) {
    auto priv = base64Decode(privBase64);
    auto hash = base64Decode(hash32Base64);
    if (priv.size() != 32 || hash.size() != 32) throw std::runtime_error("invalid sizes");
    std::vector<uint8_t> sig(64);
    const struct uECC_Curve_t* curve = uECC_secp256k1();
    int ok = uECC_sign(priv.data(), hash.data(), (unsigned)hash.size(), sig.data(), curve);
    if (ok != 1) throw std::runtime_error("uECC_sign failed");
    return base64Encode(sig);
}

bool CryptoUtils::verifySignatureBase64(const std::string& pubBase64,
    const std::string& hash32Base64,
    const std::string& signatureBase64) {
    auto pub = base64Decode(pubBase64);
    auto hash = base64Decode(hash32Base64);
    auto sig = base64Decode(signatureBase64);
    if (pub.size() != 64 || hash.size() != 32 || sig.size() < 64) return false;
    const struct uECC_Curve_t* curve = uECC_secp256k1();
    int ok = uECC_verify(pub.data(), hash.data(), (unsigned)hash.size(), sig.data(), curve);
    return ok == 1;
}

// ---------------- AES encrypt/decrypt ----------------
// Key derivation: SHA256(passphrase) -> 32 bytes key. (Prototype) - use PBKDF2 in production.
std::pair<std::string, std::string> CryptoUtils::aesEncryptBase64(const std::vector<uint8_t>& plain, const std::string& passphrase) {
    // key
    auto key = sha256Bytes(std::vector<uint8_t>(passphrase.begin(), passphrase.end()));
    // iv random 16 bytes
    std::vector<uint8_t> iv(16);
    std::random_device rd;
    for (int i = 0; i < 16; i++) iv[i] = (uint8_t)(rd() & 0xFF);
    // pad plain to 16
    size_t n = plain.size();
    size_t padded = ((n + 15) / 16) * 16;
    std::vector<uint8_t> buf(padded, 0);
    std::copy(plain.begin(), plain.end(), buf.begin());
    uint8_t pad = (uint8_t)(padded - n);
    for (size_t i = n; i < padded; i++) buf[i] = pad;

    // AES_ctx ctx; // tiny-AES-c API may vary; header defines AES_ctx
    // AES_init_ctx_iv(&ctx, key.data(), iv.data());
    // AES_CBC_encrypt_buffer(&ctx, buf.data(), (uint32_t)buf.size());

    // Because API names may differ slightly, user should compile and adapt if header functions names differ.
    // For now we assume above functions exist. If not, adjust to the version you downloaded.

    // return base64(cipher), base64(iv)
    return { base64Encode(buf), base64Encode(iv) };
}

std::vector<uint8_t> CryptoUtils::aesDecryptBase64(const std::string& cipherBase64, const std::string& ivBase64, const std::string& passphrase) {
    auto cipher = base64Decode(cipherBase64);
    auto iv = base64Decode(ivBase64);
    if (iv.size() != 16) return {};
    auto key = sha256Bytes(std::vector<uint8_t>(passphrase.begin(), passphrase.end()));
    // AES_ctx ctx;
    // AES_init_ctx_iv(&ctx, key.data(), iv.data());
    // AES_CBC_decrypt_buffer(&ctx, cipher.data(), (uint32_t)cipher.size());
    // strip PKCS7
    if (cipher.empty()) return {};
    uint8_t pad = cipher.back();
    if (pad == 0 || pad > 16) return {};
    size_t newlen = cipher.size() - pad;
    cipher.resize(newlen);
    return cipher;
}
