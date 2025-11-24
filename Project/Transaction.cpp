#include "Transaction.h"
#include "CryptoUtils.h"
#include "SerializationUtils.h"
#include "picosha2.h"
#include <sstream>
#include <iomanip>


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
    _transactionId("") 
{
    computeId();
}

//Serialize the Transaction Object into binary
std::vector<uint8_t> Transaction::serialize() const
{
    std::vector<uint8_t> out;
    SerializationUtils helper;

    //serializing all fields into binary
    // senderadd,recieveradd,amount,timestamp,signature
    helper.appendString(out, _senderAddress);
    helper.appendString(out, _receiverAddress);
    helper.appendBytes(out, &_amount, sizeof(_amount));
    helper.appendBytes(out, &_timestamp, sizeof(_timestamp));
    helper.appendString(out, _signature);

    return out;
}

std::string Transaction::hashTransaction() const
{
    // serialize to bytes
    std::vector<uint8_t> data = serialize();

    // convert bytes to std::string (binary data)
    std::string bin(data.begin(), data.end());

    // use picosha2 to compute SHA-256 hex string
    std::string hex = picosha2::hash256_hex_string(bin);

    return hex;
}

bool Transaction::verifySignature() const
{
    // Convert serialized bytes to a string
    std::vector<uint8_t> serialized = serialize();
    std::string data(serialized.begin(), serialized.end());

    // Use the *public key* to verify signature
    return CryptoUtils::verifySignature(
        _senderAddress,   // your public key
        data,             // serialized transaction data
        _signature        // stored signature
    );

}

void Transaction::computeId()
{
    _transactionId = hashTransaction();
}




//geters
std::string Transaction::getTransactionId()
{
    return this->_transactionId;
}

std::string Transaction::getSenderAddress()
{
    return this->_senderAddress;
}

std::string Transaction::getReceiverAddress()
{
    return this->_receiverAddress;
}

uint64_t Transaction::getTimestamp()
{
    return this->_timestamp;
}

std::string Transaction::getSignature()
{
    return this->_signature;
}

double Transaction::getAmount()
{
    return this->_amount;
}
