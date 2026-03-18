#pragma once
#include <cstdint>
#include <vector>
#include <stdexcept>
#include <string>

static const uint32_t P2P_HEADER_SIZE = 8;
static const uint32_t P2P_MAX_PAYLOAD = 32 * 1024 * 1024; // 32 MB hard cap
static const int     P2P_PEER_TIMEOUT_SECONDS = 120;

enum class P2PMessageType : uint32_t
{
    HANDSHAKE = 0x01,   // first message sent on every new connection
    HANDSHAKE_ACK = 0x02,   // reply to HANDSHAKE

    GET_PEERS = 0x03,   // ask peer for their known peer list (no payload)
    PEERS = 0x04,   // response: serialized P2PPeerList

    NEW_TRANSACTION = 0x05,   // gossip: serialized Transaction
    NEW_BLOCK = 0x06,   // gossip: serialized Block

    GET_BLOCKS = 0x07,   // sync request: serialized P2PGetBlocksRequest
    BLOCKS = 0x08,   // sync response: sequence of serialized Blocks

    GET_MEMPOOL = 0x09,   // ask for full mempool (no payload)
    MEMPOOL = 0x0A,   // response: sequence of serialized Transactions

    PING = 0x0B,   // keepalive (no payload)
    PONG = 0x0C,   // keepalive reply (no payload)

    REJECT = 0x0D,   // payload: UTF-8 reason string
    
    NEW_WALLET = 0x0E, // gossip: serialized P2PNewWallet

    UNKNOWN = 0xFF
};

struct P2PMessage
{
    P2PMessageType       type = P2PMessageType::UNKNOWN;
    std::vector<uint8_t> payload;

    // Flatten to bytes ready to write to socket.
    std::vector<uint8_t> serialize() const
    {
        uint32_t t = static_cast<uint32_t>(type);
        uint32_t len = static_cast<uint32_t>(payload.size());

        std::vector<uint8_t> buf;
        buf.reserve(P2P_HEADER_SIZE + len);

        buf.push_back((t >> 24) & 0xFF);
        buf.push_back((t >> 16) & 0xFF);
        buf.push_back((t >> 8) & 0xFF);
        buf.push_back((t) & 0xFF);

        buf.push_back((len >> 24) & 0xFF);
        buf.push_back((len >> 16) & 0xFF);
        buf.push_back((len >> 8) & 0xFF);
        buf.push_back((len) & 0xFF);

        buf.insert(buf.end(), payload.begin(), payload.end());
        return buf;
    }

    // Read the 8-byte header. Throws if payload too large.
    // Returns {type, payloadLength} so the caller can read the rest.
    static std::pair<P2PMessageType, uint32_t>
        parseHeader(const uint8_t* hdr)
    {
        uint32_t t =
            (uint32_t(hdr[0]) << 24) | (uint32_t(hdr[1]) << 16) |
            (uint32_t(hdr[2]) << 8) | (uint32_t(hdr[3]));

        uint32_t len =
            (uint32_t(hdr[4]) << 24) | (uint32_t(hdr[5]) << 16) |
            (uint32_t(hdr[6]) << 8) | (uint32_t(hdr[7]));

        if (len > P2P_MAX_PAYLOAD)
            throw std::runtime_error("P2P: payload too large: " +
                std::to_string(len) + " bytes");

        return { static_cast<P2PMessageType>(t), len };
    }
};

struct P2PHandshake
{
    uint32_t    chainHeight = 0;  // sender's best block height
    uint16_t    listenPort = 0;  // port the sender is listening on
    std::string nodeId;           // unique node identifier

    std::vector<uint8_t> serialize()                               const;
    static P2PHandshake  deserialize(const std::vector<uint8_t>&);
};

struct P2PPeerEntry
{
    std::string ip;
    uint16_t    port = 0;
};

struct P2PPeerList
{
    std::vector<P2PPeerEntry> peers;

    std::vector<uint8_t> serialize()                              const;
    static P2PPeerList   deserialize(const std::vector<uint8_t>&);
};

struct P2PGetBlocksRequest
{
    uint32_t fromHeight = 0;
    uint32_t maxCount = 500;

    std::vector<uint8_t> serialize()                                    const;
    static P2PGetBlocksRequest deserialize(const std::vector<uint8_t>&);
};

struct P2PNewWallet
{
    std::string name;
    std::string pubkey_base64;
    std::string enc_priv_b64;
    std::string salt_b64;
    std::string iv_b64;

    std::vector<uint8_t> serialize()                                    const;
    static P2PNewWallet deserialize(const std::vector<uint8_t>&);
};

// --------------------------------------------------------
//  Zero-payload convenience builders
// --------------------------------------------------------
inline P2PMessage makePing() { return { P2PMessageType::PING,        {} }; }
inline P2PMessage makePong() { return { P2PMessageType::PONG,        {} }; }
inline P2PMessage makeGetPeers() { return { P2PMessageType::GET_PEERS,   {} }; }
inline P2PMessage makeGetMempool() { return { P2PMessageType::GET_MEMPOOL, {} }; }
