#pragma once
#include "..\Project\Block.h"
#include "..\Project\picosha2.h"
#include "MineData.h"

class Miner 
{
private:
	Block _blockInConstruction;
	std::string _minerAddress;
	std::string _minerSignature;
	MineData _currentData;
public:
	Miner(const std::string& address);

	//block builder
	Transaction createCoinbaseTx();
	double calculateBlockReward();
	std::string buildMerkleTree(std::vector<Transaction> allTranasctions);
	void constructblock();
	//block mining
	void mineBlock();
	//block validation
	bool validateBlock();

	//To show miner's logic in Sprint3 Presentation
	void SetMineData(MineData dataForTest) { this->_currentData = dataForTest; }
};