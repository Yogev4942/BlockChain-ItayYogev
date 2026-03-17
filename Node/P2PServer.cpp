#include "P2PServer.h"
#include <iostream>

P2PServer::P2PServer(asio::io_context& io_context, uint16_t port)
    : _io_context(io_context)
    , _acceptor(io_context,
        tcp::endpoint(tcp::v4(), port))
    , _port(port)
{
}

P2PServer::~P2PServer()
{
    stop();
}

void P2PServer::start(NewPeerCallback onNewPeer)
{
    _onNewPeer = std::move(onNewPeer);
    _running = true;
    doAccept();
}

void P2PServer::stop()
{
    if (!_running)
        return;

    _running = false;
    asio::error_code ec;
    _acceptor.close(ec);
}

void P2PServer::doAccept()
{
    _acceptor.async_accept(
        [this](const asio::error_code& ec, tcp::socket socket)
        {
            if (!_running)
                return;

            if (ec)
            {
                if (ec != asio::error::operation_aborted)
                    std::cerr << "[P2PServer] accept error: "
                    << ec.message() << "\n";
                return;
            }

            // Disable Nagle — P2P messages should be sent immediately.
            asio::ip::tcp::no_delay option(true);
            socket.set_option(option);

            auto peer = std::make_shared<PeerConnection>(std::move(socket));
            if (_onNewPeer)
                _onNewPeer(peer);

            // Keep accepting.
            doAccept();
        });
}