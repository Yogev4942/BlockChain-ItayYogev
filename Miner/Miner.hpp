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
	Transaction createCoinbaseTx(uint32_t blockHeight);
	double calculateBlockReward(uint32_t blockHeight);
	std::string buildMerkleTree(std::vector<Transaction> allTransacstions);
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