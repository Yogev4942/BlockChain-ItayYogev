#pragma once
#include "IRequest.h"
#include <string>

class HelloRequest : public IRequest {
private:
    std::string _minerId;

public:
    HelloRequest() : IRequest(MessageType::HELLO_REQUEST) {}

    HelloRequest(const std::string& minerId)
        : IRequest(MessageType::HELLO_REQUEST), _minerId(minerId) {
    }

    nlohmann::json toJson() const override {
        return {
            {"id", id},
            {"type", type},
            {"payload", {
                {"miner_id", _minerId},
            }}
        };
    }

    void fromJson(const nlohmann::json& j) override {
        id = j["id"];
        type = j["type"];
        if (j.contains("payload")) {
            _minerId = j["payload"]["miner_id"];
        }
    }

    // Getters
    const std::string& getMinerId() const { return _minerId; }
};