#include "Wallet.h"
#include "CryptoUtils.h"
#include <iostream>

Wallet::Wallet() {
    auto keys = CryptoUtils::generateKeyPair();
    privateKey = keys.first;
    publicKey = keys.second;
    address = publicKey;
}

void Wallet::lock() {
    isLocked = true;
}

bool Wallet::unlock(const std::string& passphrase) {
    /// Placeholder passphrase logic
    if (passphrase == "1234") {
        isLocked = false;
        return true;
    }
    return false;
}

std::string Wallet::getPublicKey() const {
    return publicKey;
}

std::string Wallet::getAddress() const {
    return address;
}

std::string Wallet::getPrivateKey() const {
    if (isLocked)
        return "[LOCKED]";
    return privateKey;
}

std::string Wallet::signMessage(const std::string& msg) const {
    if (isLocked) return "[WALLET_LOCKED]";
    return CryptoUtils::signData(privateKey, msg);
}

bool Wallet::verifyMessage(const std::string& msg, const std::string& signature) const {
    return CryptoUtils::verifySignature(publicKey, msg, signature);
}
