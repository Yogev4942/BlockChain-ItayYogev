#include "ClientHandler.h"
#include "..\Project\MessageType.h"
#include <iostream>

ClientHandler::ClientHandler(ClientConnection* conn, Node* node, PeerManager* peerManager)
    : _connection(conn),
    _authenticated(false),
    _node(node),
    _peerManager(peerManager),
    _running(false)
{
}

ClientHandler::~ClientHandler() {
    stop();
}

void ClientHandler::start() {
    _running = true;
    _thread = std::thread(&ClientHandler::handleLoop, this);
}

void ClientHandler::stop() {
    _running = false;
    _connection->disconnect();
    if (_thread.joinable()) {
        _thread.join();
    }
}

std::string ClientHandler::getAddress() const {
    return _connection->getAddress();
}

bool ClientHandler::isConnected() const {
    return _connection->isConnected();
}

bool ClientHandler::sendJson(const nlohmann::json& message) {
    std::string jsonStr = message.dump();

    uint32_t length = static_cast<uint32_t>(jsonStr.size());
    std::vector<uint8_t> packet;

    packet.push_back((length >> 24) & 0xFF);
    packet.push_back((length >> 16) & 0xFF);
    packet.push_back((length >> 8) & 0xFF);
    packet.push_back(length & 0xFF);

    packet.insert(packet.end(), jsonStr.begin(), jsonStr.end());

    return _connection->send(packet);
}

bool ClientHandler::receiveJson(nlohmann::json& message) {
    std::vector<uint8_t> lengthBytes;
    if (!_connection->receive(lengthBytes, 4)) {
        return false;
    }

    uint32_t length = (static_cast<uint32_t>(lengthBytes[0]) << 24) |
        (static_cast<uint32_t>(lengthBytes[1]) << 16) |
        (static_cast<uint32_t>(lengthBytes[2]) << 8) |
        static_cast<uint32_t>(lengthBytes[3]);

    if (length == 0 || length > 10 * 1024 * 1024) {
        std::cerr << "[ClientHandler] Invalid message length from " << getAddress() << std::endl;
        return false;
    }

    std::vector<uint8_t> jsonBytes;
    if (!_connection->receive(jsonBytes, length)) {
        return false;
    }

    std::string jsonStr(jsonBytes.begin(), jsonBytes.end());

    try {
        message = nlohmann::json::parse(jsonStr);
        return true;
    }
    catch (const std::exception& e) {
        std::cerr << "[ClientHandler] JSON parse error from " << getAddress() << ": " << e.what() << std::endl;
        return false;
    }
}

void ClientHandler::handleLoop() {
    std::cout << "[ClientHandler] Handler started for " << getAddress() << std::endl;

    while (_running && _connection->isConnected()) {
        nlohmann::json reqJson;

        if (!receiveJson(reqJson)) {
            break;
        }

        try {
            MessageType type = reqJson["type"];

            switch (type) {
            case MessageType::HELLO_REQUEST: {
                HelloRequest req;
                req.fromJson(reqJson);
                handleHello(req);
                break;
            }

            case MessageType::MINEDATA_REQUEST: {
                if (!_authenticated) {
                    std::cerr << "[ClientHandler] Unauthenticated request from " << getAddress() << std::endl;
                    break;
                }
                MineDataRequest req;
                req.fromJson(reqJson);
                handleMineDataRequest(req);
                break;
            }

            case MessageType::SUBMIT_BLOCK_REQUEST: {
                if (!_authenticated) {
                    std::cerr << "[ClientHandler] Unauthenticated request from " << getAddress() << std::endl;
                    break;
                }
                SubmitBlockRequest req;
                req.fromJson(reqJson);
                handleSubmitBlock(req);
                break;
            }
            
            case MessageType::Get_Balance_Request: {
                if (!_authenticated) {
                    std::cerr << "[ClientHandler] Unauthenticated request from " << getAddress() << std::endl;
                    break;
                }
                GetBalanceRequest req;
                req.fromJson(reqJson);
                handleGetBalanceRequest(req);
                break;
            }

            case MessageType::Register_Request: {
                RegisterRequest req;
                req.fromJson(reqJson);
                handleRegisterRequest(req);
                break;
            }

            case MessageType::Login_Request: {
                LoginRequest req;
                req.fromJson(reqJson);
                handleLoginRequest(req);
                break;
            }

            case MessageType::Submit_Transaction_Request: {
                if (!_authenticated) {
                    std::cerr << "[ClientHandler] Unauthenticated request from " << getAddress() << std::endl;
                    break;
                }
                SubmitTransactionRequest req;
                req.fromJson(reqJson);
                handleSubmitTransactionRequest(req);
                break;
            }
            default:
                std::cerr << "[ClientHandler] Unknown message type from " << getAddress() << std::endl;
                break;
            }

        }
        catch (const std::exception& e) {
            std::cerr << "[ClientHandler] Error handling message from " << getAddress() << ": " << e.what() << std::endl;
            break;
        }
    }

    std::cout << "[ClientHandler] Handler stopped for " << getAddress() << std::endl;
}

void ClientHandler::handleHello(const HelloRequest& req) {
    HelloResponse resp;
    resp.requestId = req.getId();

    _clientId = req.getMinerId();
    _authenticated = true;

    resp.setNodeInfo("node_main");
    resp.success = true;

    sendJson(resp.toJson());

    std::cout << "[ClientHandler] Client authenticated: " << _clientId << " from " << getAddress() << std::endl;
}

void ClientHandler::handleMineDataRequest(const MineDataRequest& req) {
    MineDataResponse resp;
    resp.requestId = req.getId();

    try {
        // Use Node to get mining work
        MineData work = _node->getMiningWorkData();

        resp.setMineData(work);
        resp.success = true;

        std::cout << "[ClientHandler] Sent work to " << _clientId
            << ": block #" << work.blockHeight << std::endl;

    }
    catch (const std::exception& e) {
        resp.success = false;
        resp.error = e.what();
        std::cerr << "[ClientHandler] Failed to get mining work: " << e.what() << std::endl;
    }

    sendJson(resp.toJson());
}

void ClientHandler::handleSubmitBlock(const SubmitBlockRequest& req)
{
    SubmitBlockResponse resp;
    resp.requestId = req.getId();

    try
    {
        const Block& block = req.getBlock();

        bool accepted = _node->handleNewBlock(block);

        if (accepted)
        {
            resp.setResult(true, block.getHash(), "Block accepted");
            std::cout << "[ClientHandler] Block accepted from " << _clientId
                << ": " << block.getHash() << std::endl;

            // Broadcast the new block to all P2P peers
            if (_peerManager)
            {
                _peerManager->broadcastNewBlock(block);
            }
        }
        else
        {
            resp.setResult(false, "", "Block validation failed");
            std::cout << "[ClientHandler] Block rejected from " << _clientId << std::endl;
        }

        resp.success = true;
    }
    catch (const std::exception& e)
    {
        resp.success = false;
        resp.error = e.what();
        std::cerr << "[ClientHandler] Error processing block: " << e.what() << std::endl;
    }

    sendJson(resp.toJson());
}

void ClientHandler::handleRegisterRequest(const RegisterRequest& req) 
{
    RegisterResponse resp;
    resp.requestId = req.getId();

    try
    {
        std::string pubkey, enc_priv, salt, iv;
        resp.success = this->_node->createWallet(req.getUsername(), req.getPassword(), pubkey, enc_priv, salt, iv);
        if (!resp.success)
        {
            resp.error = "Error Registering New Wallet";
        }
        else {
            std::cout << "[ClientHandler] User Registered successfully\n";
            if (_peerManager) {
                _peerManager->broadcastNewWallet(req.getUsername(), pubkey, enc_priv, salt, iv);
            }
        }
    }
    catch (const std::exception& e)
    {
        resp.success = false;
        resp.error = e.what();
        std::cerr << "[ClientHandler] Error Registering User: " << e.what() << std::endl;
    }
    sendJson(resp.toJson());
}

void ClientHandler::handleLoginRequest(const LoginRequest& req) 
{
    LoginResponse resp;
    resp.requestId = req.getId();

    try
    {
        Wallet newWallet;
        resp.success = this->_node->loginIntoWallet(req.getUsername(), req.getPassword(), newWallet);
        if (!resp.success)
        {
            resp.error = ("Error loading Wallet");
            resp.success = false;
            std::cerr << "[ClientHandler] Error Loading Wallet for User: " << std::endl;
        }
        else 
        {
            _authenticated = true;
            resp.setWallet(newWallet);
            std::cout << "[ClientHandler] User Logged in successfuly" << std::endl;
        }

    }
    catch (const std::exception& e)
    {
        resp.success = false;
        resp.error = e.what();
        std::cerr << "[ClientHandler] Error Loading Wallet for User: " << e.what() << std::endl;
    }
    sendJson(resp.toJson());
}

void ClientHandler::handleSubmitTransactionRequest(const SubmitTransactionRequest& req)
{
    SubmitTransactionResponse resp;
    resp.requestId = req.getId();

    try
    {
        const Transaction& transaction = req.getTransaction();

        bool accepted = _node->handleNewTransaction(transaction);

        if (accepted)
        {
            resp.setResults(true, "Transaction Accepted");
            std::cout << "[ClientHandler] Transaction accepted from " << _clientId << std::endl;

            // Broadcast the new transaction to all P2P peers
            if (_peerManager)
                _peerManager->broadcastNewTransaction(transaction);

        }   
        else
        {
            resp.setResults(false, "Transaction validation failed");
            std::cout << "[ClientHandler] Transaction rejected from " << _clientId << std::endl;
        }

        resp.success = true;
    }
    catch (const std::exception& e)
    {
        resp.success = false;
        resp.error = e.what();
        std::cerr << "[ClientHandler] Error processing Transaction: " << e.what() << std::endl;
    }

    sendJson(resp.toJson());
}


void ClientHandler::handleGetBalanceRequest(const GetBalanceRequest& req) 
{
    GetBalanceResponse resp;
    resp.requestId = req.getId();

    try
    {
        resp.setBalance(this->_node->getUserBalance(req.getAddress()));
        resp.success = true;
        std::cout << "[ClientHandler] Sent balance to user successfuly" << std::endl;

    }
    catch (const std::exception& e)
    {
        resp.success = false;
        resp.error = e.what();
        std::cerr << "[ClientHandler] Error Registering User: " << e.what() << std::endl;
    }
    sendJson(resp.toJson());
}