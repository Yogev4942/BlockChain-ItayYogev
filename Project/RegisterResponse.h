#pragma once
#include "IResponse.h"
#include <string>

class RegisterResponse : public IResponse {
private:
public:
    RegisterResponse() : IResponse(MessageType::Register_Response) {}

    nlohmann::json toJson() const override {
        nlohmann::json j = {
            {"id", id},
            {"type", type},
            {"request_id", requestId},
            {"success", success},
        };

        if (!success) {
            j["error"] = error;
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
    }
};