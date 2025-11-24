#pragma once
#include <string>
#include <vector>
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
	double _amount;
	uint64_t _timestamp;
	std::string _signature; 
	std::string _transactionId;     

public:
	Transaction(const std::string& sender,
		const std::string& receiver,
		double amount,
		uint64_t timestamp,
		const std::string& signature);
	std::vector<uint8_t> serialize() const;
	std::string hashTransaction() const;
	bool verifySignature() const;
	void computeId();
<<<<<<< HEAD
	
	//getters
	std::string getSenderAddress();
	std::string getReceiverAddress();
	uint64_t getTimestamp();
	std::string getSignature();
	std::string getTransactionId();
	double getAmount();
=======
	const std::string& getTransactionId() const { return this->_transactionId; }
>>>>>>> 354dec1de8a4ae84b4cdc112e1805a729f2a4c0a
};