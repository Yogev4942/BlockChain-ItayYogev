#include "Miner.hpp"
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
    size_t
}

void Miner::constructblockheader()
{

}
