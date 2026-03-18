#include "P2PProtocol.h"
#include <stdexcept>
#include <cstring>

// --------------------------------------------------------
//  Serialization helpers (binary, no external deps)
//  Layout for variable-length fields:
//    [2 bytes: length][N bytes: data]
//  Layout for fixed fields: big-endian raw bytes
// --------------------------------------------------------

static void writeU16(std::vector<uint8_t>& buf, uint16_t v)
{
    buf.push_back((v >> 8) & 0xFF);
    buf.push_back((v) & 0xFF);
}

static void writeU32(std::vector<uint8_t>& buf, uint32_t v)
{
    buf.push_back((v >> 24) & 0xFF);
    buf.push_back((v >> 16) & 0xFF);
    buf.push_back((v >> 8) & 0xFF);
    buf.push_back((v) & 0xFF);
}

static void writeString(std::vector<uint8_t>& buf, const std::string& s)
{
    uint16_t len = static_cast<uint16_t>(s.size());
    writeU16(buf, len);
    buf.insert(buf.end(), s.begin(), s.end());
}

static uint16_t readU16(const uint8_t* p)
{
    return (uint16_t(p[0]) << 8) | uint16_t(p[1]);
}

static uint32_t readU32(const uint8_t* p)
{
    return (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) |
        (uint32_t(p[2]) << 8) | uint32_t(p[3]);
}

static std::string readString(const uint8_t* p, size_t& offset, size_t total)
{
    if (offset + 2 > total)
        throw std::runtime_error("P2PProtocol: buffer underflow reading string length");

    uint16_t len = readU16(p + offset);
    offset += 2;

    if (offset + len > total)
        throw std::runtime_error("P2PProtocol: buffer underflow reading string data");

    std::string s(reinterpret_cast<const char*>(p + offset), len);
    offset += len;
    return s;
}

// --------------------------------------------------------
//  P2PHandshake
//  [ 4 : chainHeight ][ 2 : listenPort ][ 2+N : nodeId ]
// --------------------------------------------------------
std::vector<uint8_t> P2PHandshake::serialize() const
{
    std::vector<uint8_t> buf;
    buf.reserve(4 + 2 + 2 + nodeId.size());
    writeU32(buf, chainHeight);
    writeU16(buf, listenPort);
    writeString(buf, nodeId);
    return buf;
}

P2PHandshake P2PHandshake::deserialize(const std::vector<uint8_t>& data)
{
    if (data.size() < 8)
        throw std::runtime_error("P2PHandshake::deserialize: too short");

    P2PHandshake h;
    h.chainHeight = readU32(data.data());
    h.listenPort = readU16(data.data() + 4);

    size_t offset = 6;
    h.nodeId = readString(data.data(), offset, data.size());
    return h;
}

// --------------------------------------------------------
//  P2PPeerList
//  [ 2 : count ] then per entry: [ 2+N : ip ][ 2 : port ]
// --------------------------------------------------------
std::vector<uint8_t> P2PPeerList::serialize() const
{
    std::vector<uint8_t> buf;
    writeU16(buf, static_cast<uint16_t>(peers.size()));
    for (const auto& p : peers)
    {
        writeString(buf, p.ip);
        writeU16(buf, p.port);
    }
    return buf;
}

P2PPeerList P2PPeerList::deserialize(const std::vector<uint8_t>& data)
{
    if (data.size() < 2)
        throw std::runtime_error("P2PPeerList::deserialize: too short");

    P2PPeerList list;
    size_t offset = 0;
    uint16_t count = readU16(data.data());
    offset += 2;

    for (uint16_t i = 0; i < count; i++)
    {
        P2PPeerEntry entry;
        entry.ip = readString(data.data(), offset, data.size());

        if (offset + 2 > data.size())
            throw std::runtime_error("P2PPeerList::deserialize: buffer underflow at port");

        entry.port = readU16(data.data() + offset);
        offset += 2;
        list.peers.push_back(entry);
    }
    return list;
}

// --------------------------------------------------------
//  P2PGetBlocksRequest
//  [ 4 : fromHeight ][ 4 : maxCount ]
// --------------------------------------------------------
std::vector<uint8_t> P2PGetBlocksRequest::serialize() const
{
    std::vector<uint8_t> buf;
    buf.reserve(8);
    writeU32(buf, fromHeight);
    writeU32(buf, maxCount);
    return buf;
}

P2PGetBlocksRequest P2PGetBlocksRequest::deserialize(const std::vector<uint8_t>& data)
{
    if (data.size() < 8)
        throw std::runtime_error("P2PGetBlocksRequest::deserialize: too short");

    P2PGetBlocksRequest r;
    r.fromHeight = readU32(data.data());
    r.maxCount = readU32(data.data() + 4);
    return r;
}

// --------------------------------------------------------
//  P2PNewWallet
//  [ 2+N: name ][ 2+N: pubkey ][ 2+N: enc_priv ][ 2+N: salt ][ 2+N: iv ]
// --------------------------------------------------------
std::vector<uint8_t> P2PNewWallet::serialize() const
{
    std::vector<uint8_t> buf;
    writeString(buf, name);
    writeString(buf, pubkey_base64);
    writeString(buf, enc_priv_b64);
    writeString(buf, salt_b64);
    writeString(buf, iv_b64);
    return buf;
}

P2PNewWallet P2PNewWallet::deserialize(const std::vector<uint8_t>& data)
{
    P2PNewWallet w;
    size_t offset = 0;
    w.name = readString(data.data(), offset, data.size());
    w.pubkey_base64 = readString(data.data(), offset, data.size());
    w.enc_priv_b64 = readString(data.data(), offset, data.size());
    w.salt_b64 = readString(data.data(), offset, data.size());
    w.iv_b64 = readString(data.data(), offset, data.size());
    return w;
}