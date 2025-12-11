#pragma once
#include <unordered_map>
#include <string>

class Chainstate 
{
private:
	std::unordered_map<std::string, double> _balances;
public:
	Chainstate() = default;

};