#pragma once
#include "IRequest.h"

class GetBalanceRequest : public IRequest 
{
private:
    std::string _address;
public:
    GetBalanceRequest() : IRequest(MessageType::Get_Balance_Request) {}
    GetBalanceRequest(const std::string& address) : IRequest(MessageType::Get_Balance_Request), _address(address) {}

    nlohmann::json toJson() const override {
        return {
            {"id", id},
            {"type", type},
            {"payload", {
                {"address", _address},
            }}
        };
    }

    void fromJson(const nlohmann::json& j) override {
        id = j["id"];
        type = j["type"];
        if (j.contains("payload")) {
            _address = j["payload"]["address"];
        }
    }

    std::string getAddress() const { return _address; }
};