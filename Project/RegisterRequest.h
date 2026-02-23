#pragma once
#include "IRequest.h"

class RegisterRequest : public IRequest {
public:
    RegisterRequest() : IRequest(MessageType::Register_Request) {}

    nlohmann::json toJson() const override {
        return {
            {"id", id},
            {"type", type}
        };
    }

    void fromJson(const nlohmann::json& j) override {
        id = j["id"];
        type = j["type"];
    }
};