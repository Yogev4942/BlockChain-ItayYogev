#pragma once
#include "Blockchain.h"
#include "Chainstate.h"
#include "Mempool.h"
#include "Storage.h"


class Node
{
private:
	Chainstate* _chainstate;
	Blockchain* _blockchain;
	Mempool* _mempool;
	Storage* _storage;
public:
	Node(Blockchain* bc,
		Chainstate* cs,
		Mempool* mp,
		Storage* st);

	void bootstrap();
	bool handleNewTransaction(const Transaction& tx);
private:
	bool validateTransaction(const Transaction& tx);
	bool isDuplicate(const Transaction& tx) const;
	bool hasEnoughFunds(const Transaction& tx) const;
};