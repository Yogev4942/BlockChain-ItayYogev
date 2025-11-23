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

};