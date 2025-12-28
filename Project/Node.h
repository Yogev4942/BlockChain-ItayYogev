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
public:
	Node(Blockchain* bc,
		Chainstate* cs,
		Storage* st);

	bool handleNewTransaction(const Transaction& tx);
};