#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include "Transaction.hpp"

/**
 * @brief Simple block structure (no PoW yet).
 * This block only groups transactions and links to the previous block.
 */

class Block
{
private:
    std::string _prevHash;
    std::string _hash;
    std::string _merkelroot;
    uint64_t _timestamp;
    std::vector<Transaction> _transactions;

    // Proof-of-Work fields
    uint32_t _nonce;
    unsigned int _difficulty;

public:
    // Constructor
    Block(const std::string& prevHash,
        const std::string& hash,
        const std::string& merkelroot,
        uint64_t timestamp,
        const std::vector<Transaction>& txs,
        uint32_t nonce,
        unsigned int difficulty);
    Block() = default;

    // Add transaction
    void addTransaction(const Transaction& tx);

    // Hashing
    std::string computeHash() const;

    //serialize block into binary
    std::vector<uint8_t> serializeData() const;
    //deserialize block from binary
    static Block deserialize(const std::vector<uint8_t>& buffer);


    //setter for miner in PoW
    void setNonce(int nonce) { this->_nonce = nonce; this->_hash = computeHash(); }
    // Getters
    const std::string& getHash() const { return _hash; }
    const std::string& getPrevHash() const { return _prevHash; }
    const std::vector<Transaction>& getTransactions() const { return _transactions; }
    uint32_t getNonce() const { return _nonce; }
    uint64_t getTimestamp() const { return _timestamp; }
    unsigned int getDifficulty() const { return _difficulty; }

    NLOHMANN_DEFINE_TYPE_INTRUSIVE(Block, _prevHash, _hash, _merkelroot, _timestamp, _transactions, _nonce, _difficulty)
};
