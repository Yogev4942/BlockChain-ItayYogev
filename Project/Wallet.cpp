#include "Wallet.h"
#include "CryptoUtils.h" // your provided file: generateKeyPair(), signData(), verifySignature() etc.
#include "AESUtils.h"
#include "Storage.h"
#include <iostream>

bool Wallet::createNewKeys() {
    // CryptoUtils::generateKeyPair returns pair<privBase64,pubBase64>
    auto p = CryptoUtils::generateKeyPair();
    m_privBase64 = p.first;
    m_pubBase64 = p.second;
    return true;
}
std::string Wallet::getPublicKey() const { return m_pubBase64; }
std::string Wallet::getPrivateKey() const { return m_privBase64; }
std::string Wallet::signMessage(const std::string& data) const {
    if (m_privBase64.empty()) return "";
    return CryptoUtils::signData(m_privBase64, data);
}

void Wallet::setKeys(const std::string& privBase64, const std::string& pubBase64) {
    m_privBase64 = privBase64; m_pubBase64 = pubBase64;
}
bool Wallet::saveToStorage(const std::string& dbPath, const std::string& name, const std::string& passphrase) {
    Storage st(dbPath);
    if (!st.init()) return false;
    std::string salt_b64, iv_b64;
    std::string enc_priv_b64 = AESUtils::encryptBase64(m_privBase64, passphrase, salt_b64, iv_b64);
    int outId = 0;
    return st.saveWallet(name, m_pubBase64, enc_priv_b64, salt_b64, iv_b64, outId);
}
bool Wallet::loadFromStorage(const std::string& dbPath, const std::string& name, const std::string& passphrase) {
    Storage st(dbPath);
    if (!st.init()) return false;
    StoredWallet w;
    if (!st.loadWalletByName(name, w)) return false;
    std::string priv = AESUtils::decryptBase64(w.enc_priv_b64, passphrase, w.salt_b64, w.iv_b64);
    if (priv.empty()) return false;
    m_privBase64 = priv;
    m_pubBase64 = w.pubkey_base64;
    return true;
}
