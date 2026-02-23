#pragma once
#include "IResponse.h"
#include <string>

class LoginResponse : public IResponse {
private:
    std::string _nodeId;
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
            j["payload"] = {
                {"node_id", _nodeId},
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
        }
    }

    // Setters for node to use
    void setNodeInfo(const std::string& nodeId) {
        _nodeId = nodeId;
    }

    // Getters
    const std::string& getNodeId() const { return _nodeId; }
};