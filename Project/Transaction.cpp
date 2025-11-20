#include "Transaction.h"
#include "SerializationUtils.h"

Transaction::Transaction(const std::string& sender,
    const std::string& receiver,
    double amount,
    uint64_t timestamp,
    const std::string& signature)
    : _senderAddress(sender),
    _receiverAddress(receiver),
    _amount(amount),
    _signature(signature),
    _timestamp(timestamp),
    _transactionHash("") 
{
}


std::vector<uint8_t> Transaction::serialize() const
{
    std::vector<uint8_t> out;
    SerializationUtils helper;

    //serializing all fields into binary
    helper.appendString(out, _senderAddress);
    helper.appendString(out, _receiverAddress);
    helper.appendBytes(out, &_amount, sizeof(_amount));
    helper.appendBytes(out, &_timestamp, sizeof(_timestamp));
    helper.appendString(out, _signature);

    return out;
}
