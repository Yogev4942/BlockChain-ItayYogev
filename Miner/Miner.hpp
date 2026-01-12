#pragma once
#include "Block.hpp"
#include "Transaction.hpp"

class Miner 
{
private:
	Block* _blockInConstruction;
	std::string _minerAddress;
public:
	Miner(const std::string& address);

	//block builder
	void createCoinbaseTx();
	void buildMerkleTree();
	void constructblockheader();
	//block mining
	void mineBlock();
	//block validation
	void validateBlock();
	//tcp connections:
	void connectToNodes();
	std::vector<Transaction> getTransactionsFromMempool();
	void submitValidatedBlock();
};