#pragma once
#include "IResponse.h"
#include "Wallet.h"
#include <string>

class LoginResponse : public IResponse {
private:
    std::string _nodeId;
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
            j["payload"] = {
                {"node_id", _nodeId},
                {"wallet", _wallet},
            };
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
            _nodeId = j["payload"]["node_id"];
            if (j.contains("payload") && j["payload"].contains("wallet")) {
                nlohmann::from_json(j["payload"]["wallet"], _wallet);
            }
        }
    }

    // Setters for node to use
    void setNodeInfo(const std::string& nodeId) {
        _nodeId = nodeId;
    }
    void setWallet(const Wallet& wallet) {
        _wallet = wallet;
    }

    // Getters
    const std::string& getNodeId() const { return _nodeId; }
    const Wallet& getWallet() const { return _wallet; }
};