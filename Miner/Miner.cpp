#include "Miner.hpp"
#include "picosha2.h"
#include <chrono>
#include <iostream>

Miner::Miner(const std::string& address) : _minerAddress(address) 
{}

Transaction Miner::createCoinbaseTx()
{
    double reward = calculateBlockReward(); 
    Transaction coinbaseTx("", this->_minerAddress, reward, time(nullptr), "");
    coinbaseTx.computeId();
    return coinbaseTx;

}

double Miner::calculateBlockReward()
{
    const double INITIAL_REWARD = 50.0;
    const uint32_t HALVING_INTERVAL = 210000;  // calculating reward in bitcoin
    int halvings = _currentData.blockHeight / HALVING_INTERVAL;
    double reward = INITIAL_REWARD / (1 << halvings);

    return reward;
}

/*
* @breif: building merkle tree and then returing the merkle root hash O(log2(logHeight)
*/
std::string Miner::buildMerkleTree(std::vector<Transaction> allTranasctions)
{
    std::vector<Transaction> allTransacstions = _currentData.transactions;
    if (allTransacstions.empty()) {
        return "";
    }


    //making a vector of all the hashes
    std::vector<std::string> allHashes;
    for (Transaction tx : allTranasctions)
    {
        allHashes.push_back(tx.getHash());
    }
    
    while (allHashes.size() > 1) 
    {
        std::vector<std::string> newLevel;
        for (size_t i = 0; i < allHashes.size(); i += 2) //skips 2 
        {
            if (i + 1 < allHashes.size()) {
                std::string combined = allHashes[i] + allHashes[i + 1];
                newLevel.push_back(picosha2::hash256_hex_string(combined));
            }
            else {
                std::string combined = allHashes[i] + allHashes[i]; //similar to bitcoin merkle tree creation
                newLevel.push_back(picosha2::hash256_hex_string(combined));
            }
        }
        allHashes = newLevel;
    }
    return allHashes[0]; //eventually only one will remain which is the merkle root
}

void Miner::constructblock()
{
    Transaction coinbaseTx = createCoinbaseTx();
    std::vector<Transaction> blockTransactions;
    blockTransactions.push_back(coinbaseTx);
    blockTransactions.insert(blockTransactions.end(), _currentData.transactions.begin(), _currentData.transactions.end());
    this->_blockInConstruction = Block(_currentData.previousBlockHash, "",buildMerkleTree(blockTransactions), time(nullptr), blockTransactions, 0, _currentData.difficulty);
}

/*
* @brief: "mining" the block, calculating proper hashes until the number of 0s is good
*/
void Miner::mineBlock() 
{
    int nonce = 0;
    std::cout << "\nMining Block\n";
    std::string target(this->_blockInConstruction.getDifficulty(), '0');
    do {
        nonce++;
        this->_blockInConstruction.setNonce(nonce);
        this->_blockInConstruction.computeHash();
        std::cout << "nonce: " << nonce << "Hash: " << this->_blockInConstruction.getHash();
        
    } while (this->_blockInConstruction.getHash().substr(0, this->_blockInConstruction.getDifficulty()) != target);
    this->_blockInConstruction.setNonce(nonce);
}
