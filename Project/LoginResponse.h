#pragma once
#include "..\Project\IResponse.h"
#include "..\Project\Wallet.h"
#include <string>

class LoginResponse : public IResponse {
private:
    Wallet _wallet;

public:
    LoginResponse() : IResponse(MessageType::Login_Response) {}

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
            nlohmann::json walletjson;
            nlohmann::to_json(walletjson, _wallet);
            j["payload"] = walletjson;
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
            nlohmann::from_json(j["payload"], _wallet);
        }
    }

    // Setters
    void setWallet(const Wallet& wallet) { _wallet = wallet; }

    // Getters
    const std::string& getNodeId() const { return _nodeId; }
    Wallet getWallet() const { return _wallet; }
};