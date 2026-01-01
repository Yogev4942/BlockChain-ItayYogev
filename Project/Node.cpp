#include "Node.h"

Node::Node(Blockchain* bc,
	Chainstate* cs,
	Storage* st) : _chainstate(cs),_blockchain(bc),_storage(st)
{
}
/*
bool Node::handleNewTransaction(const Transaction& tx) 
{

}
*/