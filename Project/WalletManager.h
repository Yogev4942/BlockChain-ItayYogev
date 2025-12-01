#pragma once
#include <string>
#include <vector>
#include "Wallet.h"

class WalletManager {
public:
    WalletManager(const std::string& dbPath);
    bool createAndSave(const std::string& name, const std::string& passphrase);
    bool loadWalletByName(const std::string& name, const std::string& passphrase, Wallet& outWallet);
    std::vector<std::string> listWalletNames();
private:
    std::string m_dbPath;
};
