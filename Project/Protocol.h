#pragma once

#include <cstdint>
#include <vector>
#include <string>

enum class MessageType : uint8_t
{
    HELLO = 1,
    TRANSACTION = 2,
    BLOCK = 3,
    GET_BLOCKS = 4,
    BLOCKS_RESPONSE = 5,
    PING = 6,
    PONG = 7
};

struct MessageHeader
{
    MessageType type;
    uint32_t payloadSize;
};

struct Message
{
    MessageHeader header;
    std::vector<uint8_t> payload;
};

class Protocol
{
public:
    // Serialize Message
    static std::vector<uint8_t> serialize(const Message& msg);

    // Deserialize bytes
    static bool deserialize(const std::vector<uint8_t>& buffer, Message& outMsg);

    static Message createMessage(MessageType type, const std::vector<uint8_t>& payload);
};
