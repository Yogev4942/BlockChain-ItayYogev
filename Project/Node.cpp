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


void Node::bootstrap()
{
	this->_blockchain = new Blockchain(); //constructor has create genesis block inside
	this->_mempool = new Mempool();
	this->_chainstate = new Chainstate();
	this->_storage = new Storage("Blockchain.db");
}


bool Node::handleNewTransaction(const Transaction& tx) 
{
	if (!validateTransaction(tx)) {
		return false;
	}
	fulltx newtx;
	newtx.tx = tx;
	newtx.fee = 0;
	//needs to validate the transaction before adding to mempool
	return _mempool->addTransaction(newtx);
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
	//check current mempool or storage
	if (this->_mempool->hasTransaction(tx.getId()))
	{
		return true;
	}
	Transaction transactionfromdb;
	if (this->_storage->loadTransaction(tx.getId(), transactionfromdb))
	{
		return true;
	}
	return false;
}

bool Node::hasEnoughFunds(const Transaction& tx) const 
{
	const std::string senderadd = tx.getSender();
	double amountSent = tx.getAmount();

	double amountOwned = this->_chainstate->calculateBalance(senderadd);

	double pendingSpendings = 0.0; //spendings that havent been verified yet pending in mempool
	std::vector<Transaction> pendingTxs = _mempool->getAllTransactions();

	for (const Transaction& currtx : pendingTxs) 
	{
		if (currtx.getSender() == senderadd) 
		{
			pendingSpendings += currtx.getAmount();
		}
	}
	return amountOwned > (pendingSpendings + amountSent); 
}
