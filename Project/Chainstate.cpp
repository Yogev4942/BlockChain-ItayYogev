#include "Chainstate.h"

/*
* calcuating user's balance based on his address, goes through all transactions and returns amount in possession of user
*/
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

/*
* goes through the block and updates transactions into the unordered map
*/
void Chainstate::updateUTXO(const Block& block) 
{
    //For each New transaction from the new block
    for (const Transaction& tx : block.getTransactions())
    {
        const std::string sender = tx.getSender();
        const std::string receiver = tx.getReciever();
        const double amount = tx.getAmount();
        const std::string txid = tx.getId();

        double remaining = amount;

        //searching for a match between the new tx owner and the utxos, and then updates accrodingly
        for (auto it = _utxos.begin(); it != _utxos.end() && remaining > 0; )
        {
            if (it->second.owner == sender)
            {
                remaining -= it->second.amount;
                it = _utxos.erase(it);
            }
            else
            {
                ++it;
            }
        }
        //Here we assume that the block is validated, Validation will come later on in another layer
        //Create new UTXO for receiver
        UTXOEntry newUtxo;
        newUtxo.txid = txid;
        newUtxo.index = 0;
        newUtxo.owner = receiver;
        newUtxo.amount = amount;

        std::string key = txid + ":0";
        _utxos[key] = newUtxo;
    }
}
