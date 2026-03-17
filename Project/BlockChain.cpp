#include "Blockchain.h"
#include <stdexcept>

/**
 * @brief Create empty chain and add genesis block.
 */
Blockchain::Blockchain() : _currentDifficulty(INITIAL_DIFFICULTY)
{
    createGenesisBlock();
}

uint32_t Blockchain::calculateNewDifficulty()
{
    uint32_t blockCount = _chain.size();

    uint32_t increases = blockCount / DIFFICULTY_ADJUSTMENT_INTERVAL;
    uint32_t newDifficulty = INITIAL_DIFFICULTY + increases;

    const uint32_t MAX_DIFFICULTY = 10;
    return std::min(newDifficulty, MAX_DIFFICULTY); //it will cap the difficulty 
}


/**
 * @brief Genesis block has prevHash = "0".
 */
void Blockchain::createGenesisBlock()
{
    Block genesis("0","","", static_cast<uint64_t>(time(nullptr)), {}, 0, this->_currentDifficulty);
    genesis.computeHash();
    _chain.push_back(genesis);
    _hashToHeight[genesis.getHash()] = 0;
}

/**
 * @brief Add a new block on top of the chain.
 */
void Blockchain::addBlock(const Block& block)
{
    if (validateBlock(block)) {
        uint32_t height = _chain.size();
        _chain.push_back(block);
        _hashToHeight[block.getHash()] = height;
        this->_currentDifficulty = calculateNewDifficulty();
    }
}

/*
* @brief takes a block that is being added and checks if it is valid to be inserted to the block chain
*/
bool Blockchain::validateBlock(const Block& block) const
{
    if (block.getPrevHash() != getLatestBlock().getHash())
    {
        return false;
    }
    //Check Proof of work 
    std::string hash = block.getHash();
    uint32_t difficulty = block.getDifficulty();
    std::string target(difficulty, '0'); //creates a target by difficulty as length
    if (hash.substr(0, difficulty) != target) {
        return false;  // Insufficient proof of work
    }
    if (block.computeHash() != hash) {
        return false;  // Hash mismatch (tampered block)
    }

    // 4. Validate all transactions
    for (const auto& tx : block.getTransactions()) {
        if (!tx.verifySignature()) {
            return false;  // Invalid transaction
        }
    }
    return true;
}


/**
 * @brief Very basic validation: each block's prevHash must match previous block.
 */
bool Blockchain::validateChain() const
{
    for (size_t i = 1; i < _chain.size(); i++)
    {
        if (_chain[i].getPrevHash() != _chain[i - 1].getHash())
            return false;
    }
    return true;
}

/**
 * @brief Get last block.
 */
const Block& Blockchain::getLatestBlock() const
{
    if (_chain.empty())
        throw std::runtime_error("Blockchain is empty");

    return _chain.back();
}

int Blockchain::getHeight() const
{
    return _chain.empty() ? 0 : _chain.size() - 1;
}

const Block& Blockchain::getBlockAtHeight(uint32_t height) const
{
    if (height >= _chain.size())
        throw std::runtime_error("Blockchain: height out of range");
    return _chain[height];
}