#include "Miner.hpp"

int main(void) 
{
	Miner* testminer = new Miner("AddExample");
	testminer->mineBlock();
}