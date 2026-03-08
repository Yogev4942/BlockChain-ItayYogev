#pragma once
#include "..\Project\IResponse.h"
#include "..\Project\Wallet.h"
#include <string>

class LoginResponse : public IResponse {
private:
    std::string _nodeId;
    Wallet _wallet;

public:
    LoginResponse() : IResponse(MessageType::Login_Response) {}

    nlohmann::json toJson() const override {
        // המרה מפורשת ל-int כדי למנוע שגיאת C2440 (הפיכת enum ל-json)
        nlohmann::json j = {
            {"id", id},
            {"type", static_cast<int>(type)},
            {"request_id", requestId},
            {"success", success}
        };

        if (!success) {
            j["error"] = error;
        }
        else {
            // פתרון לשגיאת C3889: פירוק ידני של Wallet ל-JSON
            // במקום להסתמך על nlohmann::to_json שלא מוגדר ל-Wallet
            nlohmann::json walletJson = {
                {"public_key", _wallet.getPublicKey()},
                {"private_key", _wallet.getPrivateKey()}
            };

            j["payload"] = {
                {"node_id", _nodeId},
                {"wallet", walletJson}
            };
        }
        return j;
    }

    void fromJson(const nlohmann::json& j) override {
        id = j.value("id", 0);

        // פתרון לשגיאת C2440: המרה בטוחה מ-int חזרה ל-enum MessageType
        if (j.contains("type") && j["type"].is_number()) {
            type = static_cast<MessageType>(j["type"].get<int>());
        }

        requestId = j.value("request_id", "");
        success = j.value("success", false);

        if (!success) {
            if (j.contains("error")) error = j["error"];
        }
        else if (j.contains("payload")) {
            const auto& payload = j["payload"];
            _nodeId = payload.value("node_id", "");

            if (payload.contains("wallet")) {
                const auto& w_j = payload["wallet"];
                // פתרון לשגיאת C3889: בנייה ידנית של האובייקט מה-JSON
                _wallet.setKeys(
                    w_j.value("private_key", ""),
                    w_j.value("public_key", "")
                );
            }
        }
    }

    // Setters
    void setNodeInfo(const std::string& nodeId) { _nodeId = nodeId; }
    void setWallet(const Wallet& wallet) { _wallet = wallet; }

    // Getters
    const std::string& getNodeId() const { return _nodeId; }
    const Wallet& getWallet() const { return _wallet; }
};