#include "Node.h"

Node::Node(Blockchain* bc,
	Chainstate* cs,
	Mempool* mp,
	Storage* st) :
	_chainstate(cs),
	_blockchain(bc),
	_mempool(mp),
	_storage(st)
{}


bool Node::handleNewTransaction(const Transaction& tx) 
{
	if (!validateTransaction(tx)) {
		return false;
	}
	//needs to validate the transaction before adding to mempool
	return _mempool->addTransaction(tx);
}

bool Node::validateTransaction(const Transaction& tx)
{
	if (!tx.verifySignature())
	{
		return false;
	}
	if (this->isDuplicate(tx))
	{
		return false;
	}
	if (!hasEnoughFunds(tx))
	{
		return false;
	}
	if (tx.getAmount() <= 0)
	{
		return false;
	}
	if (tx.getReciever().length() < 1 || tx.getSender().length() < 1)
	{
		return false;
	}
	return true;
}

bool Node::isDuplicate(const Transaction& tx) const 
{

}

bool Node::hasEnoughFunds(const Transaction& tx) const 
{

}
