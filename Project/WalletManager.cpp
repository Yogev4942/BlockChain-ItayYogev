#include "WalletManager.h"
#include "Storage.h"

WalletManager::WalletManager(const std::string& dbPath) : m_dbPath(dbPath) {}

bool WalletManager::createAndSave(const std::string& name, const std::string& passphrase) {
    Wallet w;
    w.createNewKeys();
    return w.saveToStorage(m_dbPath, name, passphrase);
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
