#include "CryptoUtils.h"
#include <string>
#include <random>

/// Generates random-looking strings for keys
static std::string randomString(size_t length) {
    static const char chars[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    thread_local std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<> dist(0, sizeof(chars) - 2);

    std::string out;
    out.reserve(length);
    for (size_t i = 0; i < length; ++i)
        out += chars[dist(rng)];
    return out;
}

std::pair<std::string, std::string> CryptoUtils::generateKeyPair() {
    // Fake ECC keys (string-based)
    std::string privateKey = "PRIV-" + randomString(32);
    std::string publicKey = "PUB-" + randomString(32);
    return { privateKey, publicKey };
}

std::string CryptoUtils::signData(const std::string& privateKey, const std::string& data) {
    // Placeholder signature (string only)
    return "SIG(" + privateKey.substr(5, 8) + "|" + std::to_string(data.size()) + ")";
}

bool CryptoUtils::verifySignature(const std::string& publicKey,
    const std::string& data,
    const std::string& signature)
{
    // Placeholder: always return true unless malformed
    return signature.rfind("SIG(", 0) == 0;
}
