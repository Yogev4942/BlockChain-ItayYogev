#include <iostream>
#include "WalletManager.h"
#include "Transaction.h"

int main() {
    std::cout << "=== Wallet + Transaction Demo ===\n";
    const std::string DB = "wallets_demo.db";
    WalletManager mgr(DB);

    std::string name = "alice";
    std::string pass = "test-pass-123";

    std::cout << "Creating and saving wallet '" << name << "'...\n";
    if (!mgr.createAndSave(name, pass)) { std::cerr << "Failed to create wallet\n"; return 1; }
    std::cout << "Saved.\n";

    auto names = mgr.listWalletNames();
    std::cout << "Stored wallets:\n";
    for (auto& n : names) std::cout << " - " << n << "\n";

    Wallet w;
    std::cout << "Loading wallet '" << name << "'...\n";
    if (!mgr.loadWalletByName(name, pass, w)) { std::cerr << "Load failed\n"; return 1; }
    std::cout << "Loaded. Pubkey: " << w.getPublicKey() << "\n";

    // Create and sign transaction
    uint64_t ts = 1234567890;
    Transaction tx(w.getPublicKey(), "receiver_pubkey_123", 10.5, ts, "");
    auto data = tx.serializeWithoutSignature();
    std::string dataStr(data.begin(), data.end());
    std::string sig = w.signMessage(dataStr);
    tx.setSignature(sig);
    tx.computeId();
    std::cout << "TXID: " << tx.getId() << "\n";
    bool ok = tx.verifySignature();
    std::cout << "Signature valid? " << (ok ? "YES" : "NO") << "\n";

    return 0;
}
