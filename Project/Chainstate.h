#pragma once
#include <unordered_map>
#include <string>
#include "Block.h"


//Unspent Transaction output
struct UTXOEntry {
	std::string txid;
	int index;              // output index
	std::string owner;      // public key
	double amount;
};


class Chainstate 
{
private:
	std::unordered_map<std::string, UTXOEntry> _balances;
	//map of adresses and their balance
public:
	Chainstate() = default;

	double calculateBalance(const std::string& address) const;

	void updateUTXO(const Block& block);
};