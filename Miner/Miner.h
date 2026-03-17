#pragma once
#include "..\Project\Block.h"
#include "..\Project\MineData.h"
#include "..\Project\Wallet.h"

class Miner 
{
private:
	Wallet* _minerWallet;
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
	void constructBlock();
	//block mining
	void mineBlock();
	//block validation
	bool validateBlock();

	//Setters
	void setMineData(MineData dataForTest) { this->_currentData = dataForTest; }
	//Getters
	Block getMinedBlock() { return this->_blockInConstruction; }
	std::string getMinerAddress() const { return _minerAddress; }
	const MineData& getCurrentMineData() const { return _currentData; }
};