#include "Miner.h"
#include "..\Project\picosha2.h"
#include <chrono>
#include <iostream>

Miner::Miner(const std::string& address) : _minerAddress(address) 
{}

Transaction Miner::createCoinbaseTx()
{
    double reward = calculateBlockReward(); 
    Transaction coinbaseTx("", this->_minerAddress, reward, time(nullptr), "");
    coinbaseTx.setSignature("SIG");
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
* @breif: building merkle tree and then returing the merkle root hash
*/
std::string Miner::buildMerkleTree(std::vector<Transaction> allTransactions)
{
    if (allTransactions.empty()) {
        return "";
    }
    if (allTransactions.size() == 1) {
        return allTransactions[0].getHash();
    }

    //making a vector of all the hashes
    std::vector<std::string> allHashes;
    for (Transaction tx : allTransactions)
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

void Miner::constructBlock()
{
    Transaction coinbaseTx = createCoinbaseTx();
    std::vector<Transaction> blockTransactions;
    blockTransactions.push_back(coinbaseTx);
    blockTransactions.insert(blockTransactions.end(), _currentData.transactions.begin(), _currentData.transactions.end());
    for (const auto& tx : blockTransactions)
    {
        if (tx.verifySignature()) //extra verifiction although mempool txs should be verified
        {
            blockTransactions.push_back(tx);
        }
    }

    this->_blockInConstruction = Block(_currentData.previousBlockHash, "",buildMerkleTree(blockTransactions), time(nullptr), blockTransactions, 0, _currentData.difficulty);
}

/*
* @brief: "mining" the block, calculating proper hashes until the number of 0s in the beginning is the same as difficulty
*/
void Miner::mineBlock() 
{
    std::cout << "\nStarting To Mine Block\nDifficulty: " << this->_currentData.difficulty << "\n";

    std::string target(_blockInConstruction.getDifficulty(), '0');
    uint32_t nonce = 0;
    uint32_t attempts = 0;
    auto startTime = std::chrono::high_resolution_clock::now();
    while (true) {
        _blockInConstruction.setNonce(nonce);
        // Get the hash
        std::string hash = _blockInConstruction.getHash();
        attempts++;
        // Check if valid
        if (hash.substr(0, _blockInConstruction.getDifficulty()) == target) {
            auto endTime = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
                endTime - startTime
            );

            std::cout << "\nBlock Mined succesfully\nAttempts: " << attempts
                << "\nFinal Hash: " << hash << "\nTime Taken: " << duration.count() << " milliseconds\n" <<  std::endl;
            break;
        }
        if (attempts % 100    == 0)
            std::cout << "Attempt: " << attempts << " Current hash: " << hash << std::endl;

        nonce++;
    }
}

bool Miner::validateBlock() {
    std::string hash = _blockInConstruction.getHash();
    std::string target(_currentData.difficulty, '0');
    //check PoW, that hash has enough 0s
    if (hash.substr(0, _currentData.difficulty) != target) {
        std::cerr << "Insufficient proof of work" << std::endl;
        return false;
    }
    // check hash
    if (_blockInConstruction.computeHash() != hash) {
        std::cerr << "Hash verification failed" << std::endl;
        return false;
    }
    //check coinbase Transaction
    const auto& txs = _blockInConstruction.getTransactions();
    if (txs.empty() || txs[0].getSender() != "") {
        std::cerr << "Invalid coinbase transaction" << std::endl;
        return false;
    }
    // check reward amount is valid
    double expectedReward = calculateBlockReward();
    if (std::abs(txs[0].getAmount() - expectedReward) > 0.0001) {
        std::cerr << "Incorrect coinbase amount" << std::endl;
        return false;
    }
    std::cout << "Self-validation passed" << std::endl;
    return true;
}