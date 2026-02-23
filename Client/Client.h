#pragma once
#include "..\Project\Wallet.h"
#include <string>

class Client 
{
private:
	std::string _clientAdd;
public:
	Client();
	Client(std::string _address);
};