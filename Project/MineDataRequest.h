#pragma once
#include "IRequest.h"

class MineDataRequest : public IRequest {
public:
    MineDataRequest() : IRequest(MessageType::MINEDATA_REQUEST) {}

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