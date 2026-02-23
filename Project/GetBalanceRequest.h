#pragma once
#include "IRequest.h"

class GetBalanceRequest : public IRequest {
private:
    std::string _address;
public:
    GetBalanceRequest(const std::string& addr)
        : IRequest(MessageType::GET_BALANCE_REQUEST), _address(addr) {}

    nlohmann::json toJson() const override {
        return { {"id", id}, {"type", type}, {"payload", {{"address", _address}}} };
    }
    void fromJson(const nlohmann::json& j) override { _address = j["payload"]["address"]; }
    std::string getAddress() const { return _address; }
};