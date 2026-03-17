#pragma once
#include "TcpServer.h"
#include "ClientHandler.h"
#include <vector>
#include <memory>
#include <thread>
#include <mutex>
#include <atomic>
#include "Node.h"

// Manages all miner/client connections
class NodeServer {
private:
    std::unique_ptr<TcpServer> _server;
    Node* _node;
    PeerManager* _peerManager;

    std::vector<std::unique_ptr<ClientHandler>> _clients;
    std::mutex _clientsMutex;

    std::thread _acceptThread;
    std::atomic<bool> _running;

    void acceptLoop();
    void cleanupDisconnectedClients();

public:
    NodeServer(int port, Node* node, PeerManager* peermanager);
    ~NodeServer();

    bool start();
    void stop();

    size_t getClientCount();
    bool isRunning() const { return _running; }
};