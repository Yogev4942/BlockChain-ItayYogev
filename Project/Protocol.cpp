#include "Protocol.h"
#include <cstring>
#include "Protocol.h"
#include <cstring>

/**
 * @brief Converts a Message object into a raw byte vector for transmission.
 * Format: [Type (1 byte)] [PayloadSize (4 bytes)] [Payload (N bytes)]
 */
    std::vector<uint8_t> Protocol::serialize(const Message& msg) {
    std::vector<uint8_t> buffer;

    // 1. Pack Message Type
    buffer.push_back(static_cast<uint8_t>(msg.header.type));

    // 2. Pack Payload Size as 4-byte Little Endian
    uint32_t size = msg.header.payloadSize;
    for (int i = 0; i < 4; ++i) {
        buffer.push_back(static_cast<uint8_t>((size >> (i * 8)) & 0xFF));
    }

    // 3. Pack Payload Data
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

/* @brief Factory method to create a Message object with proper header initialization.
 */
Message Protocol::createMessage(MessageType type, const std::vector<uint8_t>& payload) {
    Message msg;
    msg.header.type = type;
    msg.header.payloadSize = static_cast<uint32_t>(payload.size()); // Corrected to uint32
    msg.payload = payload;
    return msg;
}
/*


*
*
*   SPECIAUL SELERIZATION FUNCTIONS 
*
*

//emptyqs
std::vector<uint8_t> Protocol::serializeString(const Transaction& tx)
{
    return std::vector<uint8_t>();
}

std::vector<uint8_t> Protocol::serializeTransactionPayload(const Transaction& tx)
{
    std::vector<uint8_t> payload;

    auto appendString = [&](const std::string& s) {
        uint32_t len = static_cast<uint32_t>(s.size());
        for (int i = 0; i < 4; ++i) payload.push_back((len >> (i * 8)) & 0xFF);
        payload.insert(payload.end(), s.begin(), s.end());
    };

    auto appendRaw = [&](const void* data, size_t size) {
        const uint8_t* bytes = static_cast<const uint8_t*>(data);
        payload.insert(payload.end(), bytes, bytes + size);
    };


    
    appendString(tx.getSender());
    appendString(tx.getReciever());
    appendRaw(&(tx.getAmount()), sizeof(double));
    appendString(tx._signature);
    appendRaw(&tx._timestamp, sizeof(uint64_t));
    appendString(tx._transactionId);
    
    return payload;
}
*/