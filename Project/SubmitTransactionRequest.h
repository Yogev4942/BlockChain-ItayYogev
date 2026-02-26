#pragma once
#include "IRequest.h"
#include "Transaction.h"

class SubmitTransactionRequest : public IRequest 
{
private:
	Transaction _sentTx;
public:
    SubmitTransactionRequest() : IRequest(MessageType::Submit_Transaction_Request) {}

    SubmitTransactionRequest(const Transaction& tx)
        : IRequest(MessageType::Submit_Transaction_Request), _sentTx(tx) {
    }

    nlohmann::json toJson() const override {
        nlohmann::json transactionJson;
        nlohmann::to_json(transactionJson, _sentTx);
        return {
            {"id", id},
            {"type", type},
            {"payload", {
                {"transaction", transactionJson}
            }}
        };
    }

    void fromJson(const nlohmann::json& j) override {
        id = j["id"];
        type = j["type"];
        if (j.contains("payload") && j["payload"].contains("transaction")) {
            nlohmann::from_json(j["payload"]["transaction"], _sentTx);
        }
    }

    const Transaction& getTransaction() const { return this->_sentTx; }
};