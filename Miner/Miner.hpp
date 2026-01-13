#pragma once
#include "Block.hpp"
#include "Transaction.hpp"
#include "MineData.h"

class Miner 
{
private:
	Block* _blockInConstruction;
	std::string _minerAddress;
	std::string _minerSignature;
	MineData _currentData;
public:
	Miner(const std::string& address);

	//block builder
	Transaction createCoinbaseTx();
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