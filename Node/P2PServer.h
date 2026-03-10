#pragma once
#include "..\asio-master\asio\include\asio.hpp"
#include "PeerConnection.h"
#include <functional>
#include <memory>
#include <cstdint>

using asio::ip::tcp;

class P2PServer
{
public:
    using NewPeerCallback = std::function<void(std::shared_ptr<PeerConnection>)>;

    // io_context is owned by PeerManager — passed by reference.
    P2PServer(asio::io_context& io_context, uint16_t port);
    ~P2PServer();

    // Begin accepting. onNewPeer is called for every inbound socket.
    void start(NewPeerCallback onNewPeer);

    // Stop accepting (does not close already-accepted peers).
    void stop();

    uint16_t port()      const { return _port; }
    bool     isRunning() const { return _running; }

private:
    void doAccept();

    asio::io_context& _io_context;
    tcp::acceptor     _acceptor;
    uint16_t          _port;
    bool              _running = false;
    NewPeerCallback   _onNewPeer;
};
