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

        double consumed = 0.0;

        //searching for a match between the new tx owner and the utxos, and then updates accordingly
        for (auto it = _utxos.begin(); it != _utxos.end() && consumed < amount; )
        {
            if (it->second.owner == sender)
            {
                consumed += it->second.amount;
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

        // Create change UTXO back to sender if consumed > amount
        double change = consumed - amount;
        if (change > 0.0001 && !sender.empty())
        {
            UTXOEntry changeUtxo;
            changeUtxo.txid = txid;
            changeUtxo.index = 1;
            changeUtxo.owner = sender;
            changeUtxo.amount = change;

            std::string changeKey = txid + ":1";
            _utxos[changeKey] = changeUtxo;
        }
    }
}
