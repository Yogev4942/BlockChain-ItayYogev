#include "Blockchain.h"
#include <stdexcept>

#define DIFFICULTY 0

/**
 * @brief Create empty chain and add genesis block.
 */
Blockchain::Blockchain()
{
    createGenesisBlock();
}

/**
 * @brief Genesis block has prevHash = "0".
 */
void Blockchain::createGenesisBlock()
{
    Block genesis("0","", static_cast<uint64_t>(time(nullptr)),{},0,DIFFICULTY);
    genesis.finalize();
    _chain.push_back(genesis);
}

/**
 * @brief Add a new block on top of the chain.
 */
void Blockchain::addBlock(const Block& block)
{
    _chain.push_back(block);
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
