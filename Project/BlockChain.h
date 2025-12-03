#pragma once
#include "Block.h"
#include <vector>
#include <ctime>

/**
 * @brief A minimal blockchain (no PoW, no difficulty).
 */
class Blockchain
{
private:
    std::vector<Block> _chain;

public:
    Blockchain();

    // Create and add the first block (Genesis)
    void createGenesisBlock();

    // Add block to chain
    void addBlock(const Block& block);

    // Validate chain integrity
    bool validateChain() const;

    // Get last block
    const Block& getLatestBlock() const;

    // Get full chain
    const std::vector<Block>& getChain() const { return _chain; }
};
