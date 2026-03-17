#pragma once
#include "IResponse.h"

class GetBalanceResponse : public IResponse 
{
private:
	double _balance;
public:
	GetBalanceResponse() : IResponse(MessageType::Get_Balance_Response) {}

    nlohmann::json toJson() const override {
        nlohmann::json j = {
            {"id", id},
            {"type", type},
            {"request_id", requestId},
            {"success", success}
        };

        if (!success) {
            j["error"] = error;
        }
        else {
            j["payload"] = _balance;
        }
        return j;
    }

    void fromJson(const nlohmann::json& j) override {
        id = j["id"];
        type = j["type"];
        requestId = j["request_id"];
        success = j["success"];

        if (!success && j.contains("error")) {
            error = j["error"];
        }
        else if (j.contains("payload")) {
            _balance = j["payload"];
        }
    }

    // Setter for node to use
    void setBalance(const double data) {
        _balance = data;
    }

    // Getter for client to use
    const double getBalance() const { return _balance; }
};