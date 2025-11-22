#pragma once
#include <string>

/// Wallet object storing keys and providing signing ability.
/// Keys are stored as simple strings (no binary formats).
/// This is a placeholder wallet suitable for early development.

class Wallet {
private:
    std::string privateKey;
    std::string publicKey;
    std::string address;
    bool isLocked = false;

public:
    /// Creates a wallet with new keypair
    Wallet();

    /// Locks the wallet (no signing allowed)
    void lock();

    /// Unlocks the wallet using a passphrase (placeholder)
    bool unlock(const std::string& passphrase);

    /// Returns public key
    std::string getPublicKey() const;

    /// Returns wallet address (same as public key for now)
    std::string getAddress() const;

    /// Returns private key (only if unlocked)
    std::string getPrivateKey() const;

    /// Signs the given message
    std::string signMessage(const std::string& msg) const;

    /// Verifies a signature
    bool verifyMessage(const std::string& msg, const std::string& signature) const;
};
