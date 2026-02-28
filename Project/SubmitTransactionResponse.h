#pragma once
#include "IResponse.h"
#include <string>


class SubmitTransactionResponse : public IResponse
{
private:
    bool _accepted;
    std::string _reason;
public:
    SubmitTransactionResponse() : IResponse(MessageType::Submit_Transaction_Response) , _accepted(false)
    {}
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
                {"reason", _reason}
            };
            return j;
        }
    }

    void fromJson(const nlohmann::json& j) override 
    {
        id = j["id"];
        type = j["type"];
        requestId = j["request_id"];
        success = j["success"];

        if (!success && j.contains("error")) {
            error = j["error"];
        }
        else if (j.contains("payload")) {
            _accepted = j["payload"]["accepted"];
            _reason = j["payload"]["reason"];
        }
       
    }

    bool isAccepted() const { return _accepted; }
    const std::string& getReason() const { return _reason; }

    void setResults(bool accepted, std::string reason) 
    {
        this->_accepted = accepted;
        this->_reason = reason;
    }
};