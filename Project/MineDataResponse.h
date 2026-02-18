#pragma once
#include "IResponse.h"
#include "MineData.h"

class MineDataResponse : public IResponse {
private:
    MineData _mineData;

public:
    MineDataResponse() : IResponse(MessageType::MINEDATA_RESPONSE) {}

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
            // MineData has NLOHMANN_DEFINE_TYPE_INTRUSIVE
            nlohmann::json mineDataJson;
            nlohmann::to_json(mineDataJson, _mineData);
            j["payload"] = mineDataJson;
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
            nlohmann::from_json(j["payload"], _mineData);
        }
    }

    // Setter for node to use
    void setMineData(const MineData& data) {
        _mineData = data;
    }

    // Getter for miner to use
    const MineData& getMineData() const { return _mineData; }
};