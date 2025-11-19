#pragma once
#include <string>
#include <cstdint>

/// <summary>
/// The Transaction Class is responsible for holding onto Transaction information,
/// such as receiver/sender address and so on.
/// </summary>

class Transaction
{
private:
	std::string _senderAddress;
	std::string _receiverAddress;
	unsigned int _amount;
	std::string signature;
	uint64_t _timestamp;
	std::string _signature; 
	std::string _transactionHash;     

public:
	Transaction();
	std::string serialize() const;
};