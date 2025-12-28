#pragma once
#include "Blockchain.h"
#include "Chainstate.h"
//#include "Mempool.h"
#include "Storage.h"


class Node 
{
private:
	Chainstate* _chainstate;
	Blockchain* _blockchain;
	Storage* _storage;
public:
	Node(Blockchain* bc,
		Chainstate* cs,
		Storage* st);

	bool handleNewTransaction(const Transaction& tx);
	bool validateTransaction(const Transaction& tx);
private:
	bool isDuplicate(const Transaction& tx) const;
	bool hasEnoughFunds(const Transaction& tx) const;

};