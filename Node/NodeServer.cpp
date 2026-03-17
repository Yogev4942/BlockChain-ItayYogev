#include "NodeServer.h"
#include <iostream>
#include <algorithm>

NodeServer::NodeServer(int port, Node* node,PeerManager* peermanager)
    : _server(std::make_unique<TcpServer>(port)),
    _node(node),
    _peerManager(peermanager),
    _running(false)
{
}

NodeServer::~NodeServer() {
    stop();
}

bool NodeServer::start() {
    if (!_server->start()) {
        return false;
    }

    _running = true;
    _acceptThread = std::thread(&NodeServer::acceptLoop, this);

    std::cout << "[NodeServer] Server started on port " << _server->getPort() << std::endl;
    return true;
}

void NodeServer::stop() {
    _running = false;
    _server->stop();

    if (_acceptThread.joinable()) {
        _acceptThread.join();
    }

    std::lock_guard<std::mutex> lock(_clientsMutex);
    for (auto& client : _clients) {
        client->stop();
    }
    _clients.clear();

    std::cout << "[NodeServer] Server stopped" << std::endl;
}

void NodeServer::acceptLoop() {
    while (_running) {
        ClientConnection* clientConn = _server->acceptClient();

        if (clientConn) {
            auto handler = std::make_unique<ClientHandler>(clientConn, _node, _peerManager);
            handler->start();

            std::lock_guard<std::mutex> lock(_clientsMutex);
            _clients.push_back(std::move(handler));

            cleanupDisconnectedClients();
        }
    }
}

void NodeServer::cleanupDisconnectedClients() {
    _clients.erase(
        std::remove_if(_clients.begin(), _clients.end(),
            [](const std::unique_ptr<ClientHandler>& client) {
                return !client->isConnected();
            }),
        _clients.end()
    );
}

size_t NodeServer::getClientCount() {
    std::lock_guard<std::mutex> lock(_clientsMutex);
    return _clients.size();
}