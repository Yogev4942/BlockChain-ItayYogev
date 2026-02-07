#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include "json.hpp"

class Transaction {
public:
    Transaction() = default;

    Transaction(const std::string& senderPubKey,
        const std::string& receiverPubKey,
        double amount,
        uint64_t timestamp,
        const std::string& signature);
    Transaction(const Transaction& other) = default;
    std::vector<uint8_t> serialize() const;
    std::vector<uint8_t> serializeWithoutSignature() const;
    std::string hashTransaction() const;
    void computeId();
    void setSignature(const std::string& s);
    std::string getId() const { return _transactionId; }
    bool verifySignature() const;
    static Transaction deserialize(const std::vector<uint8_t>& buffer);


    std::string getSender() const { return this->_senderPublicKey; }
    std::string getReciever() const { return this->_receiverPublicKey; }
    double getAmount() const { return this->_amount; }
    uint64_t getTimestamp() const { return this->_timestamp; }
    std::string getSignature() const { return this->_signature; }
    std::string getHash() const { return this->hashTransaction(); }

    friend class Storage;
private:

    std::string _senderPublicKey;
    std::string _receiverPublicKey;
    double _amount;
    std::string _signature;
    uint64_t _timestamp;
    std::string _transactionId;

    NLOHMANN_DEFINE_TYPE_INTRUSIVE(Transaction, _senderPublicKey, _receiverPublicKey,
        _amount, _signature, _timestamp, _transactionId)
};

struct fulltx {
    Transaction tx;
    double fee;
};