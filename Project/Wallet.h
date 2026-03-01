#pragma once
#include <string>

class Wallet {
public:
    Wallet() = default;
    bool createNewKeys();
    std::string getPublicKey() const;
    std::string getPrivateKey() const;
    std::string signMessage(const std::string& data) const;
    void setKeys(const std::string& privBase64, const std::string& pubBase64);
    bool saveToStorage(const std::string& dbPath, const std::string& name, const std::string& passphrase);
    bool loadFromStorage(const std::string& dbPath, const std::string& name, const std::string& passphrase);
private:
    std::string m_pubBase64;
    std::string m_privBase64;
};
