#pragma once
#include "..\Project\Block.h"
#include "..\Project\MineData.h"
#include "..\Project\Wallet.h"

class Miner 
{
private:
	Wallet _minerWallet;
	Block _blockInConstruction;
	MineData _currentData;
public:
	Miner();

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
	void setWallet(Wallet wallet) { this->_minerWallet = wallet; }
	//Getters
	Block getMinedBlock() { return this->_blockInConstruction; }
	std::string getMinerAddress() const { return _minerWallet.getPublicKey(); }
	const MineData& getCurrentMineData() const { return _currentData; }
};