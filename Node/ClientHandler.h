#pragma once
#include "TcpServer.h"
#include "..\Project\HelloRequest.h"
#include "..\Project\MineDataRequest.h"
#include "..\Project\SubmitBlockRequest.h"
#include "..\Project\HelloResponse.h"
#include "..\Project\MineDataResponse.h"
#include "..\Project\SubmitBlockResponse.h"
#include "..\Project\RegisterRequest.h"
#include "..\Project\RegisterResponse.h"
#include "..\Project\LoginRequest.h"
#include "..\Project\LoginResponse.h"
#include "..\Project\SubmitTransactionRequest.h"
#include "..\Project\SubmitTransactionResponse.h"
#include "..\Project\GetBalanceRequest.h"
#include "..\Project\GetBalanceResponse.h"
#include "..\Project\json.h"
#include "PeerManager.h"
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
    PeerManager* _peerManager; //uses peermanager to complete certain events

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
    // client's message handlers
    void handleRegisterRequest(const RegisterRequest& req);
    void handleLoginRequest(const LoginRequest& req);
    void handleSubmitTransactionRequest(const SubmitTransactionRequest& req);
    void handleGetBalanceRequest(const GetBalanceRequest& req);
public:
    ClientHandler(ClientConnection* conn, Node* node, PeerManager* peerManager);
    ~ClientHandler();

    void start();
    void stop();

    std::string getClientId() const { return _clientId; }
    std::string getAddress() const;
    bool isConnected() const;
};