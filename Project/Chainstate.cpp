#include "Chainstate.h"

double Chainstate::calculateBalance(const std::string& address) const
{
    double balance = 0.0;

    for (const auto& pair : _utxos)
    {
        const UTXOEntry& utxo = pair.second;

        if (utxo.owner == address)
        {
            balance += utxo.amount;
        }
    }

    return balance;
}


void Chainstate::updateUTXO(const Block& block) 
{
    
}
