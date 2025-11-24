#include "Block.h"
#include <openssl/sha.h>
#include <sstream>
#include <iomanip>
#include <ctime>

Block::Block(const std::string& prevHash,
	const std::vector<Transaction>& txs,
	unsigned int difficulty) : _previousBlockHash(prevHash),
	_transactions(txs), _difficulty(difficulty)
{}

std::string Block::calculateHash() const 
{
    std::stringstream ss;

    ss << _previousBlockHash
        << _timestamp
        << _nonce;

    for (const auto& tx : _transactions)
        ss << tx.getTransactionId();

    std::string input = ss.str();

    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256(reinterpret_cast<const unsigned char*>(input.c_str()),
        input.size(),
        hash);

    std::stringstream hex;
    for (unsigned char c : hash)
        hex << std::hex << std::setw(2) << std::setfill('0') << (int)c;

    return hex.str();
}
void Block::mineBlock() 
{
    std::string target(this->_difficulty, '0');

    do {
        this->_nonce++;
        this->_blockHash = calculateHash();
    } while (this->_blockHash.substr(0, this->_difficulty) != target);

}

bool Block::validateBlock() const
{
    std::string target(this->_difficulty, '0');
    if (_blockHash.substr(0, this->_difficulty) != target)
        return false;

    if (calculateHash() != this->_blockHash)
        return false;

    for (const auto& tx : this->_transactions)
        if (!tx.verifySignature())
            return false;

    return true;
}