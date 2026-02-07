#pragma once
#include "Message.h"

// Interface for all requests
class IRequest : public Message {
public:
    IRequest(MessageType type) : Message(type) {}
    virtual ~IRequest() = default;

    // All requests must implement serialization
    virtual nlohmann::json toJson() const override = 0;
    virtual void fromJson(const nlohmann::json& j) override = 0;
};
