#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include <ostream>

class Transaction;

class Mempool {
public:
    Mempool() = default;

    // Add a transaction to the mempool
    // Returns false if transaction already exists
    bool addTransaction(const Transaction& tx);

    // Check if a transaction exists by txId
    bool hasTransaction(const std::string& txId) const;

    // Remove a transaction from the mempool
    void removeTransaction(const std::string& txId);

    // Get a transaction by txId
    bool getTransaction(const std::string& txId, Transaction& outTx) const;

    // Get all transactions (unordered)
    std::vector<Transaction> getAllTransactions() const;

    // Get transactions ordered by fee (highest first)
    // maxCount limits how many transactions are returned
    std::vector<Transaction> getTransactionsByFee(size_t maxCount) const;

    // Clear mempool (used after block acceptance)
    void clear();

    // Number of transactions currently in mempool
    size_t size() const;

private:
    // txId -> Transaction
    std::unordered_map<std::string, Transaction> m_transactions;
};
