#pragma once
#include <string>
#include <vector>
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

public:
    // Constructor
    Block(const std::string& prevHash, uint64_t timestamp);

    // Add a transaction to the block
    void addTransaction(const Transaction& tx);

    // Compute block hash (simple: hash of prevHash + all tx hashes)
    std::string computeHash() const;

    // Finalize block hash
    void finalize();

    // Getters
    const std::string& getHash() const { return _hash; }
    const std::string& getPrevHash() const { return _prevHash; }
    const std::vector<Transaction>& getTransactions() const { return _transactions; }
    uint64_t getTimestamp() const { return _timestamp; }
};
