#pragma once
#include "IRequest.h"
#include <string>

class LoginRequest : public IRequest {
private:
    std::string _publicKey;

public:
    LoginRequest() : IRequest(MessageType::Login_Request) {}

    LoginRequest(const std::string& address)
        : IRequest(MessageType::Login_Request), _publicKey(address) {
    }

    nlohmann::json toJson() const override {
        return {
            {"id", id},
            {"type", type},
            {"payload", {
                {"address", _publicKey},
            }}
        };
    }

    void fromJson(const nlohmann::json& j) override {
        id = j["id"];
        type = j["type"];
        if (j.contains("payload")) {
            _publicKey = j["payload"]["address"];
        }
    }

    // Getters
    const std::string& getMinerId() const { return _publicKey; }
};