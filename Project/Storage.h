#pragma once
#include <string>
#include <vector>

struct StoredWallet {
    int id;
    std::string name;
    std::string pubkey_base64;
    std::string enc_priv_b64;
    std::string salt_b64;
    std::string iv_b64;
};

class Storage {
public:
    Storage(const std::string& dbPath);
    ~Storage();
    bool init();
    bool saveWallet(const std::string& name,
        const std::string& pubkey_base64,
        const std::string& enc_priv_b64,
        const std::string& salt_b64,
        const std::string& iv_b64,
        int& outId);
    bool loadWalletByName(const std::string& name, StoredWallet& out);
    std::vector<StoredWallet> listWallets();
    bool removeWallet(const std::string& name);
private:
    std::string m_path;
    void* m_db;
};
