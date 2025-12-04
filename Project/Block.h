#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include "Transaction.h"

/**
 * @brief Simple block structure (no PoW yet).
 * This block only groups transactions and links to the previous block.
 */

class Block
{
private:
    std::string _prevHash;
    std::string _hash;
    uint64_t _timestamp;
    std::vector<Transaction> _transactions;

    // Proof-of-Work fields
    uint32_t _nonce;
    unsigned int _difficulty;

public:
    // Constructor
    Block(const std::string& prevHash,
        uint64_t timestamp,
        const std::vector<Transaction>& txs,
        unsigned int difficulty);

    // Add transaction
    void addTransaction(const Transaction& tx);

    // Hashing
    std::string computeHash() const;

    // Mine block (find nonce)
    void mine();

    // Finalize without PoW (optional)
    void finalize();
    //serialize block into binary
    std::vector<uint8_t> serializeData() const;


    // Getters
    const std::string& getHash() const { return _hash; }
    const std::string& getPrevHash() const { return _prevHash; }
    const std::vector<Transaction>& getTransactions() const { return _transactions; }
    uint32_t getNonce() const { return _nonce; }
    uint64_t getTimestamp() const { return _timestamp; }
    unsigned int getDifficulty() const { return _difficulty; }
};
