#pragma once

#include <iostream>
#include <vector>
class Transaction {

};


class Wallet
{
private:
	std::vector<Transaction> localTransactions;
	std::string _privateKey;
	std::string _publicKey;
	std::string _address;
	std::string _keystorePath;
	bool _isUnlocked;

	std::string generatePrivateKey();
	std::string generatePublicKey(const std::string& privKeyHex);
	bool saveToFile(encryptedPriv, _publicKey, "keystore.json");
public:
	
	Wallet(std::string passpharse);


};

