#pragma once
#include "IResponse.h"
#include <string>

class RegisterResponse : public IResponse {
private:
    std::string _publicKey;

public:
    RegisterResponse() : IResponse(MessageType::Register_Response) {}

    nlohmann::json toJson() const override {
        nlohmann::json j = {
            {"id", id},
            {"type", type},
            {"request_id", requestId},
            {"success", success},
            {"generated_address",_publicKey}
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
        _publicKey = j["generated_address"];

        if (!success && j.contains("error")) {
            error = j["error"];
        }
    }

    // Setter for node to use
    void setAddress(const std::string& data) {
        _publicKey = data;
    }

    // Getter for client to use
    const std::string getMineData() const { return _publicKey; }
};