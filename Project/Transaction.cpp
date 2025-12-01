#include "Transaction.h"
#include "SerializationUtils.h"
#include "picosha2.h"
#include "CryptoUtils.h" // uses your existing CryptoUtils interface
#include <string>

Transaction::Transaction(const std::string& senderPubKey,
    const std::string& receiverPubKey,
    double amount,
    uint64_t timestamp,
    const std::string& signature)
    : _senderPublicKey(senderPubKey), _receiverPublicKey(receiverPubKey),
    _amount(amount), _signature(signature), _timestamp(timestamp), _transactionId("") {}

std::vector<uint8_t> Transaction::serialize() const {
    SerializationUtils helper;
    std::vector<uint8_t> out;
    helper.appendString(out, _senderPublicKey);
    helper.appendString(out, _receiverPublicKey);
    helper.appendBytes(out, &_amount, sizeof(_amount));
    helper.appendBytes(out, &_timestamp, sizeof(_timestamp));
    helper.appendString(out, _signature);
    return out;
}
std::vector<uint8_t> Transaction::serializeWithoutSignature() const {
    SerializationUtils helper;
    std::vector<uint8_t> out;
    helper.appendString(out, _senderPublicKey);
    helper.appendString(out, _receiverPublicKey);
    helper.appendBytes(out, &_amount, sizeof(_amount));
    helper.appendBytes(out, &_timestamp, sizeof(_timestamp));
    return out;
}

std::string Transaction::hashTransaction() const {
    auto data = serializeWithoutSignature();
    std::string bin(data.begin(), data.end());
    return picosha2::hash256_hex_string(bin);
}

void Transaction::computeId() { _transactionId = hashTransaction(); }
void Transaction::setSignature(const std::string& s) { _signature = s; }

bool Transaction::verifySignature() const {
    auto data = serializeWithoutSignature();
    std::string bin(data.begin(), data.end());
    // CryptoUtils::verifySignature(publicKey, data, signature) expected interface
    return CryptoUtils::verifySignature(_senderPublicKey, bin, _signature);
}
