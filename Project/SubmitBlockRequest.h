#pragma once
#include "IRequest.h"
#include "Block.h"

class SubmitBlockRequest : public IRequest 
{
private:
	Block _block;
public:
    SubmitBlockRequest() : IRequest(MessageType::SUBMIT_BLOCK_REQUEST) {}

    SubmitBlockRequest(const Block& block)
        : IRequest(MessageType::SUBMIT_BLOCK_REQUEST), _block(block) {
    }

    nlohmann::json toJson() const override {
        nlohmann::json blockJson;
        nlohmann::to_json(blockJson, _block);
        return {
            {"id", id},
            {"type", type},
            {"payload", {
                {"block", blockJson}
            }}
        };
    }

    void fromJson(const nlohmann::json& j) override {
        id = j["id"];
        type = j["type"];
        if (j.contains("payload") && j["payload"].contains("block")) {
            nlohmann::from_json(j["payload"]["block"], _block);
        }
    }
    
    const Block& getBlock() const { return _block; }
};