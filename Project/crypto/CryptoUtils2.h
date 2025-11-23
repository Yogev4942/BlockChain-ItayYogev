#pragma once
#include <string>
#include <vector>

/// CryptoUtils - wrapper for micro-ecc (uECC) + tiny-AES-c + picosha2
/// Exposes simple string-based functions:
///  - generateKeypairBase64() -> pair<pubBase64, privBase64>
///  - signBase64(privBase64, hash32Base64) -> signatureBase64
///  - verifyBase64(pubBase64, hash32Base64, signatureBase64) -> bool
///  - aesEncryptBase64(plainBytes, passphrase) -> base64(cipher + iv)
///  - aesDecryptBase64(cipherAndIvBase64, passphrase) -> plain bytes

namespace CryptoUtils {

    // Generates ECC keypair (secp256k1). Returns pair<pubBase64, privBase64>
    std::pair<std::string, std::string> generateKeypairBase64();

    // Signs 32-byte hash (hash32Base64) using private key (privBase64). Returns signatureBase64 (raw 64 bytes).
    std::string signHashBase64(const std::string& privBase64, const std::string& hash32Base64);

    // Verifies signature. pubBase64 = 64-byte raw public key (X||Y)
    bool verifySignatureBase64(const std::string& pubBase64,
        const std::string& hash32Base64,
        const std::string& signatureBase64);

    // AES-256-CBC encrypt plain bytes with passphrase. Returns JSON-like base64 blob: cipher||iv (we return separate fields or combined).
    // For simplicity we return base64(cipher) and base64(iv) as a pair.
    std::pair<std::string, std::string> aesEncryptBase64(const std::vector<uint8_t>& plain, const std::string& passphrase);

    // Decrypt: provide base64(cipher) and base64(iv) and passphrase -> returns plain bytes (empty on failure)
    std::vector<uint8_t> aesDecryptBase64(const std::string& cipherBase64, const std::string& ivBase64, const std::string& passphrase);

    // helpers: base64 encode/decode and sha256 (used internally)
    std::string base64Encode(const std::vector<uint8_t>& data);
    std::vector<uint8_t> base64Decode(const std::string& b64);
    std::vector<uint8_t> sha256Bytes(const std::vector<uint8_t>& data);
}
