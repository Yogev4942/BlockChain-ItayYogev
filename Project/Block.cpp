#include "Block.h"
#include "picosha2.h"

/**
 * @brief Create new block with a previous hash reference.
 */
Block::Block(const std::string& prevHash, uint64_t timestamp)
    : _prevHash(prevHash),
    _timestamp(timestamp),
    _hash("")
{
}

/**
 * @brief Add a transaction to this block (no validation yet).
 */
void Block::addTransaction(const Transaction& tx)
{
    _transactions.push_back(tx);
}

/**
 * @brief Compute hash of the block.
 * This is NOT PoW! Just a simple deterministic hash.
 */
std::string Block::computeHash() const
{
    std::string blockData = _prevHash + std::to_string(_timestamp);

    // Add each transaction hash
    for (const auto& tx : _transactions)
        blockData += tx.hashTransaction();

    return picosha2::hash256_hex_string(blockData);
}

/**
 * @brief Lock-in the block hash after building the block.
 */
void Block::finalize()
{
    _hash = computeHash();
}
