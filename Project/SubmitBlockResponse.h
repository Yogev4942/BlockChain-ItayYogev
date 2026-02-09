#pragma once
#include "IResponse.h"
#include <string>

class SubmitBlockResponse : public IResponse {
private:
    bool _accepted;
    std::string _blockHash;
    std::string _reason;

public:
    SubmitBlockResponse()
        : IResponse(MessageType::SUBMIT_BLOCK_RESPONSE), _accepted(false) {
    }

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
                {"accepted", _accepted},
                {"block_hash", _blockHash},
                {"reason", _reason}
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
            _accepted = j["payload"]["accepted"];
            _blockHash = j["payload"]["block_hash"];
            _reason = j["payload"]["reason"];
        }
    }

    // Setters for node to use
    void setResult(bool accepted, const std::string& blockHash, const std::string& reason) {
        _accepted = accepted;
        _blockHash = blockHash;
        _reason = reason;
    }

    // Getters for miner to use
    bool isAccepted() const { return _accepted; }
    const std::string& getBlockHash() const { return _blockHash; }
    const std::string& getReason() const { return _reason; }
};