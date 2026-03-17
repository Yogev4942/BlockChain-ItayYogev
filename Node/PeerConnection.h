#pragma once
#include "..\asio-master\asio\include\asio.hpp"
#include "P2PProtocol.h"
#include <memory>
#include <string>
#include <functional>
#include <deque>
#include <mutex>
#include <atomic>
#include <chrono>
#include <array>

using asio::ip::tcp;

struct PeerInfo
{
    std::string ip;
    uint16_t    listenPort = 0;
    uint32_t    chainHeight = 0;
    std::string nodeId;
    bool        handshakeDone = false;
};

class PeerConnection : public std::enable_shared_from_this<PeerConnection>
{
public:
    using MessageCallback = std::function<void(std::shared_ptr<PeerConnection>,
        P2PMessage)>;
    using DisconnectCallback = std::function<void(std::shared_ptr<PeerConnection>)>;

    explicit PeerConnection(tcp::socket socket);
    ~PeerConnection();

    void start(MessageCallback    onMessage,
        DisconnectCallback onDisconnect);

    void close();

    // ---- Send (thread-safe) ---------------------------------
    void send(const P2PMessage& msg);

    // ---- Accessors ------------------------------------------
    const PeerInfo& info()        const { return _info; }
    PeerInfo& info() { return _info; }
    bool            isConnected() const { return _connected.load(); }
    uint64_t        id()          const { return _id; }

    // Seconds since any data was received from this peer.
    int secondsSinceLastActivity() const;

private:
    // ---- Async read pipeline --------------------------------
    void readHeader();
    void readPayload(P2PMessageType type, uint32_t length);

    // ---- Async write pipeline -------------------------------
    void doWrite();

    // ---- Error handling -------------------------------------
    void handleError(const asio::error_code& ec, const char* where);

    // ---- Members --------------------------------------------
    tcp::socket  _socket;
    PeerInfo     _info;

    // Read side — single reader, no mutex needed
    std::array<uint8_t, P2P_HEADER_SIZE> _headerBuf;

    // Write side — may be enqueued from any thread
    std::deque<std::vector<uint8_t>> _sendQueue;
    std::mutex                       _sendMutex;
    bool                             _writing = false;  // guarded by _sendMutex

    MessageCallback    _onMessage;
    DisconnectCallback _onDisconnect;

    std::atomic<bool>                     _connected{ false };
    std::chrono::steady_clock::time_point _lastActivity;
    mutable std::mutex                    _activityMutex;

    static std::atomic<uint64_t> _idCounter;
    uint64_t _id;
};
