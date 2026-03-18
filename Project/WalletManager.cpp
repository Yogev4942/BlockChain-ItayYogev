#include "WalletManager.h"
#include "Storage.h"

WalletManager::WalletManager(const std::string& dbPath) : m_dbPath(dbPath) {}

bool WalletManager::createAndSave(const std::string& name, const std::string& passphrase, std::string& outPubkey, std::string& outEncPriv, std::string& outSalt, std::string& outIv) {
    Wallet w;
    w.createNewKeys();
    bool saved = w.saveToStorage(m_dbPath, name, passphrase);
    if (saved) {
        StoredWallet sw;
        Storage st(m_dbPath);
        st.init();
        if (st.loadWalletByName(name, sw)) {
            outPubkey = sw.pubkey_base64;
            outEncPriv = sw.enc_priv_b64;
            outSalt = sw.salt_b64;
            outIv = sw.iv_b64;
            return true;
        }
    }
    return false;
}

bool WalletManager::saveExternalWallet(const std::string& name, const std::string& pubkey, const std::string& enc_priv, const std::string& salt, const std::string& iv) {
    Storage st(m_dbPath);
    st.init();
    StoredWallet existing;
    if (st.loadWalletByName(name, existing)) return false; // Already exists
    int outId = 0;
    return st.saveWallet(name, pubkey, enc_priv, salt, iv, outId);
}
bool WalletManager::loadWalletByName(const std::string& name, const std::string& passphrase, Wallet& outWallet) {
    return outWallet.loadFromStorage(m_dbPath, name, passphrase);
}
std::vector<std::string> WalletManager::listWalletNames() {
    Storage st(m_dbPath); st.init();
    auto list = st.listWallets();
    std::vector<std::string> names;
    for (auto& w : list) names.push_back(w.name);
    return names;
}
