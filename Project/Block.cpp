#include "Block.h"
#include "picosha2.h"
#include <sstream>
#include <iomanip>
#include "SerializationUtils.h"

Block::Block(const std::string& prevHash,
    const std::string& hash,
    const std::string& merkelroot,
    uint64_t timestamp,
    const std::vector<Transaction>& txs,
    uint32_t nonce,
    unsigned int difficulty)
    : _prevHash(prevHash),
    _hash(hash),
    _merkelroot(merkelroot),
    _timestamp(timestamp),
    _transactions(txs),
    _nonce(nonce),
    _difficulty(difficulty)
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
    std::stringstream ss;
    ss << _prevHash
        << _merkelroot
        << _timestamp
        << _difficulty
        << _nonce;
    std::string data = ss.str();
    return picosha2::hash256_hex_string(data);
}

std::vector<uint8_t> Block::serializeData() const
{
    std::vector<uint8_t> out;

    // prevHash
    uint32_t prevLen = (uint32_t)_prevHash.size();
    SerializationUtils::appendBytes(out, &prevLen, sizeof(prevLen));
    SerializationUtils::appendBytes(out, _prevHash.data(), prevLen);

    // hash
    uint32_t hashLen = (uint32_t)_hash.size();
    SerializationUtils::appendBytes(out, &hashLen, sizeof(hashLen));
    SerializationUtils::appendBytes(out, _hash.data(), hashLen);

    // merkelroot  ← THIS WAS MISSING
    uint32_t merkelLen = (uint32_t)_merkelroot.size();
    SerializationUtils::appendBytes(out, &merkelLen, sizeof(merkelLen));
    SerializationUtils::appendBytes(out, _merkelroot.data(), merkelLen);

    // timestamp
    SerializationUtils::appendBytes(out, &_timestamp, sizeof(_timestamp));

    // difficulty & nonce
    SerializationUtils::appendBytes(out, &_difficulty, sizeof(_difficulty));
    SerializationUtils::appendBytes(out, &_nonce, sizeof(_nonce));

    // transaction count
    uint32_t count = (uint32_t)_transactions.size();
    SerializationUtils::appendBytes(out, &count, sizeof(count));

    // each transaction
    for (const auto& tx : _transactions)
    {
        std::vector<uint8_t> tbytes = tx.serialize();
        uint32_t txlen = (uint32_t)tbytes.size();
        SerializationUtils::appendBytes(out, &txlen, sizeof(txlen));
        SerializationUtils::appendBytes(out, tbytes.data(), txlen);
    }

    return out;
}

Block Block::deserialize(const std::vector<uint8_t>& buffer)
{
    size_t offset = 0;

    // 1. prevHash
    uint32_t prevLen;
    memcpy(&prevLen, &buffer[offset], sizeof(prevLen));
    offset += sizeof(prevLen);

    std::string prevHash((const char*)&buffer[offset], prevLen);
    offset += prevLen;

    // 2. hash
    uint32_t hashLen;
    memcpy(&hashLen, &buffer[offset], sizeof(hashLen));
    offset += sizeof(hashLen);

    std::string hash((const char*)&buffer[offset], hashLen);
    offset += hashLen;

    //3. merkelroot
    uint32_t merkelrootlen;
    memcpy(&merkelrootlen, &buffer[offset], sizeof(merkelrootlen));
    offset += sizeof(merkelrootlen);

    std::string merkelroot((const char*)&buffer[offset], merkelrootlen);
    offset += merkelrootlen;


    // 4. timestamp
    uint64_t timestamp;
    memcpy(&timestamp, &buffer[offset], sizeof(timestamp));
    offset += sizeof(timestamp);

    // 5. difficulty
    unsigned int difficulty;
    memcpy(&difficulty, &buffer[offset], sizeof(difficulty));
    offset += sizeof(difficulty);

    // 6. nonce
    uint32_t nonce;
    memcpy(&nonce, &buffer[offset], sizeof(nonce));
    offset += sizeof(nonce);

    // 7. transactions
    uint32_t count;
    memcpy(&count, &buffer[offset], sizeof(count));
    offset += sizeof(count);

    std::vector<Transaction> txs;
    txs.reserve(count);

    for (uint32_t i = 0; i < count; i++) {
        uint32_t txlen;
        memcpy(&txlen, &buffer[offset], sizeof(txlen));
        offset += sizeof(txlen);

        std::vector<uint8_t> txbytes(txlen);
        memcpy(txbytes.data(), &buffer[offset], txlen);
        offset += txlen;

        txs.push_back(Transaction::deserialize(txbytes));
    }

    // create block
    Block b(prevHash, hash, merkelroot, timestamp, txs, nonce, difficulty);
    return b;
}
