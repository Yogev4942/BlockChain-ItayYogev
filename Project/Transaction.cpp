#include "Transaction.h"
#include "CryptoUtils.h"
#include "SerializationUtils.h"
#include <openssl/sha.h>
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
    //using the serialize func to serialize the Transaction
    std::vector<uint8_t> data = serialize(); 

    unsigned char hash[SHA256_DIGEST_LENGTH]; 
    //use SHA256 on Transaction
    SHA256(data.data(), data.size(), hash); 

    std::stringstream ss;     
    // convert hash bytes -> hex string
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++)
        ss << std::hex << std::setw(2) << std::setfill('0') << (int)hash[i];

    return ss.str();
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
