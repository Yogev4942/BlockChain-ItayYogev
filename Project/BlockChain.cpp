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
    Block genesis("0","", static_cast<uint64_t>(time(nullptr)),{},0,this->_currentDifficulty);
    genesis.finalize();
    _chain.push_back(genesis);
    _hashToHeight[genesis.getHash()] = 0;
}

/**
 * @brief Add a new block on top of the chain.
 */
void Blockchain::addBlock(const Block& block)
{
    uint32_t height = _chain.size();
    _chain.push_back(block);
    _hashToHeight[block.getHash()] = height; 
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

int Blockchain::getLatestBlockHeight() const 
{
    return _chain.empty() ? 0 : _chain.size() - 1;
}