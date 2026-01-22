#include "Protocol.h"
#include <cstring>

std::vector<uint8_t> Protocol::serialize(const Message& msg)
{
    std::vector<uint8_t> buffer;

    // Header
    buffer.push_back(static_cast<uint8_t>(msg.header.type));

    uint32_t size = msg.header.payloadSize;
    for (int i = 0; i < 4; ++i)
    {
        buffer.push_back(static_cast<uint8_t>((size >> (i * 8)) & 0xFF));
    }

    // Payload
    buffer.insert(buffer.end(), msg.payload.begin(), msg.payload.end());

    return buffer;
}

bool Protocol::deserialize(const std::vector<uint8_t>& buffer, Message& outMsg)
{
    if (buffer.size() < 5)
        return false;

    // Type
    outMsg.header.type = static_cast<MessageType>(buffer[0]);

    // Payload size
    uint32_t size = 0;
    for (int i = 0; i < 4; ++i)
    {
        size |= (buffer[1 + i] << (i * 8));
    }
    outMsg.header.payloadSize = size;

    if (buffer.size() < 5 + size)
        return false;

    outMsg.payload.assign(buffer.begin() + 5, buffer.begin() + 5 + size);

    return true;
}

Message Protocol::createMessage(MessageType type, const std::vector<uint8_t>& payload)
{
    Message msg;
    msg.header.type = type;
    msg.header.payloadSize = static_cast<uint32_t>(payload.size());
    msg.payload = payload;
    return msg;
}
