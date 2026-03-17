#pragma once
#include "Block.h"
#include <vector>
#include <unordered_map>
#include <ctime>


class Blockchain
{
private:
    std::vector<Block> _chain;
    std::unordered_map<std::string, uint32_t> _hashToHeight;
    uint32_t _currentDifficulty; //changin difficulty

    static const uint32_t INITIAL_DIFFICULTY = 4;
    static const uint32_t DIFFICULTY_ADJUSTMENT_INTERVAL = 10;

    uint32_t calculateNewDifficulty();
public:
    Blockchain();

    // Create and add the first block (Genesis)
    void createGenesisBlock();

    // Add block to chain
    void addBlock(const Block& block);
    
    //validate block added to chain on node level
    bool validateBlock(const Block& block) const;

    // Validate chain integrity
    bool validateChain() const;

    // Get last block
    const Block& getLatestBlock() const;

    //get latest block height
    int getHeight() const;

    const Block& getBlockAtHeight(uint32_t height) const;

    uint32_t getDifficulty() const { return this->_currentDifficulty; }

    // Get full chain
    const std::vector<Block>& getChain() const { return _chain; }
};
