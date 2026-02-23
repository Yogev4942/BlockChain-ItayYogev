#pragma once
#include "IRequest.h"

class GetBalanceRequest : public IRequest 
{
public:
    GetBalanceRequest() : IRequest(MessageType::GetBalanceRequest) {}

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
    void fromJson(const nlohmann::json& j) override { _address = j["payload"]["address"]; }
    std::string getAddress() const { return _address; }
};