#pragma once
#include <string>
#include <vector>
#include "Wallet.h"

class WalletManager {
public:
    WalletManager(const std::string& dbPath);
    bool createAndSave(const std::string& name, const std::string& passphrase, std::string& outPubkey, std::string& outEncPriv, std::string& outSalt, std::string& outIv);
    bool saveExternalWallet(const std::string& name, const std::string& pubkey, const std::string& enc_priv, const std::string& salt, const std::string& iv);
    bool loadWalletByName(const std::string& name, const std::string& passphrase, Wallet& outWallet);
    std::vector<std::string> listWalletNames();
private:
    std::string m_dbPath;
};
