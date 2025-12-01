#pragma once
#include <string>
#include <vector>
#include "Transaction.h"

class Block
{
private:
	std::string _previousBlockHash;
	std::vector<Transaction> _transactions;
	unsigned int _difficulty;
	unsigned int _nonce;
	uint64_t _timestamp;
	std::string _blockHash;
public:
	Block(const std::string& prevHash,
		const std::vector<Transaction>& txs,
		unsigned int difficulty);

	std::string calculateHash() const;
	void mineBlock();

	bool validateBlock() const;

	//Getters (for private fields)
	const std::string& getHash() const { return this->_blockHash; }
	const std::string& getPrevHash() const { return this->_previousBlockHash; }
	unsigned int getNonce() const { return this->_nonce; }
	uint64_t getTimestamp() const { return this->_timestamp; }
};