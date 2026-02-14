#pragma once
#include "TcpServer.h"
#include "HelloRequest.h"
#include "MineDataRequest.h"
#include "SubmitBlockRequest.h"
#include "HelloResponse.h"
#include "MineDataResponse.h"
#include "SubmitBlockResponse.h"
#include "json.h"
#include <memory>
#include <thread>
#include <atomic>
#include "Node.h"

// Handles ONE miner or client connection
class ClientHandler {
private:
    std::unique_ptr<ClientConnection> _connection;
    std::string _clientId;
    bool _authenticated;

    Node* _node;  // Uses Node instead of individual pointers

    std::thread _thread;
    std::atomic<bool> _running;

    void handleLoop();

    // JSON protocol
    bool sendJson(const nlohmann::json& message);
    bool receiveJson(nlohmann::json& message);

    // Message handlers
    void handleHello(const HelloRequest& req);
    void handleMineDataRequest(const MineDataRequest& req);
    void handleSubmitBlock(const SubmitBlockRequest& req);

public:
    ClientHandler(ClientConnection* conn, Node* node);
    ~ClientHandler();

    void start();
    void stop();

    std::string getClientId() const { return _clientId; }
    std::string getAddress() const;
    bool isConnected() const;
};