#include "Miner.hpp"
#include "picosha2.h"
#include <chrono>

Miner::Miner(const std::string& address) : _minerAddress(address) 
{}

Transaction Miner::createCoinbaseTx(uint32_t blockHeight)
{
    double reward = calculateBlockReward(blockHeight);

	return Transaction("", this->_minerAddress, reward, time(nullptr), "signature");
}

double Miner::calculateBlockReward(uint32_t blockHeight)
{
    const double INITIAL_REWARD = 50.0;
    const uint32_t HALVING_INTERVAL = 210000;  // calculating reward in bitcoin
    int halvings = blockHeight / HALVING_INTERVAL;

    double reward = INITIAL_REWARD / (1 << halvings);

    return reward;
}

/*
* @breif: building merkle tree and then returing the merkle root hash
*/
std::string Miner::buildMerkleTree(std::vector<Transaction> allTransacstions)
{
    if (allTransacstions.empty()) {
        return "";
    }

    //making a vector of all the hashes
    std::vector<std::string> allHashes;
    for (Transaction tx : allTransacstions) 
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
                std::string combined = allHashes[i] + allHashes[i];
                newLevel.push_back(picosha2::hash256_hex_string(combined));
            }
        }
        allHashes = newLevel;
    }
    return allHashes[0]; //eventually only one will remain which is the merkle root
}

void Miner::constructblockheader()
{

}
