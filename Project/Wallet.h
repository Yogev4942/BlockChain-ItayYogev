#pragma once
#include <string>
#include "Json.h"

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
    NLOHMANN_DEFINE_TYPE_INTRUSIVE(Wallet, m_pubBase64, m_privBase64)

    std::string m_pubBase64;
    std::string m_privBase64;
};
