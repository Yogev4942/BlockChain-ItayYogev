#include "Block.h"
#include "picosha2.h"
#include <sstream>
#include <iomanip>
#include "SerializationUtils.h"

Block::Block(const std::string& prevHash,
    uint64_t timestamp,
    const std::vector<Transaction>& txs,
    unsigned int difficulty)
    : _prevHash(prevHash),
    _timestamp(timestamp),
    _transactions(txs),
    _difficulty(difficulty),
    _nonce(0),
    _hash("")
{
}

/**
 * @brief Add a transaction to the block
 */
void Block::addTransaction(const Transaction& tx)
{
    _transactions.push_back(tx);
}

/**
 * @brief Compute block hash (includes PoW)
 */
std::string Block::computeHash() const
{
    std::string data = _prevHash +
        std::to_string(_timestamp) +
        std::to_string(_nonce);

    // Add transaction hashes
    for (const auto& tx : _transactions)
        data += tx.hashTransaction();

    return picosha2::hash256_hex_string(data);
}

/**
 * @brief Mine until hash has <difficulty> leading zeros
 */
void Block::mine()
{
    std::string target(_difficulty, '0');

    do {
        _nonce++;
        _hash = computeHash();
    } while (_hash.substr(0, _difficulty) != target);
}

/**
 * @brief Finalize (no mining, useful when loading from DB)
 */
void Block::finalize()
{
    _hash = computeHash();
}

std::vector<uint8_t> Block::serializeData() const
{
    std::vector<uint8_t> out;
    SerializationUtils helper;
    // serialize timestamp
    helper.appendBytes(out, &_timestamp, sizeof(_timestamp));

    // serialize number of transactions
    uint32_t count = (uint32_t)_transactions.size();
    SerializationUtils::appendBytes(out, &count, sizeof(count));

    // serialize each transaction as bytes
    for (const auto& tx : _transactions)
    {
        std::vector<uint8_t> tbytes = tx.serialize();
        uint32_t txlen = (uint32_t)tbytes.size();

        // first length of transaction
        SerializationUtils::appendBytes(out, &txlen, sizeof(txlen));

        // then the actual serialized transaction
        SerializationUtils::appendBytes(out, tbytes.data(), tbytes.size());
    }

    return out;
}
