#include "Miner.hpp"
#include <chrono>

Miner::Miner(const std::string& address) : _minerAddress(address) 
{}

Transaction Miner::createCoinbaseTx()
{
	return Transaction("", this->_minerAddress, 1, time(nullptr), "signature");
}

void Miner::buildMerkleTree()
{

}

void Miner::constructblockheader()
{

}
