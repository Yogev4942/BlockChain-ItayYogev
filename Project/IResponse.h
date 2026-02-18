#pragma once
#include "Message.h"

// Interface for all responses
class IResponse : public Message {
public:
    std::string requestId;  // Links back to the request
    bool success;
    std::string error;

    IResponse(MessageType type) : Message(type), success(true) {}
    virtual ~IResponse() = default;

    bool isError() const { return !success; }

    virtual nlohmann::json toJson() const override = 0;
    virtual void fromJson(const nlohmann::json& j) override = 0;
};