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


/*
* A class that checks the chainstate of the users, its main purpose is to calculate
* the remaining amount of coing a user got based on all of his transactions, (each block that contains transaction 
will be saved in the chainstate for calculating)
*/
class Chainstate 
{
private:
	std::unordered_map<std::string, UTXOEntry> _utxos;
	//map of adresses and their balance
public:
	Chainstate() = default;

	double calculateBalance(const std::string& address) const;

	void updateUTXO(const Block& block);
};