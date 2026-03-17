#include "UserConnection.h"
#include "../Project/HelloRequest.h"
#include "../Project/HelloResponse.h"
#include "../Project/GetBalanceRequest.h"
#include "../Project/GetBalanceResponse.h"
#include "../Project/LoginRequest.h"
#include "../Project/LoginResponse.h"
#include "../Project/RegisterRequest.h"
#include "../Project/RegisterResponse.h"
#include <iostream>

UserConnection::UserConnection(const std::string& nodeAddress, int port)
    : _client(std::make_unique<TcpClient>(nodeAddress, port)) {}

UserConnection::~UserConnection() { disconnect(); }

bool UserConnection::connect() {
    if (!_client->connect())
    {
        return true;
    }
    return false;
}

bool UserConnection::sendTransaction(const Transaction& tx) {
    if (!isConnected()) return false;

    // שימוש במחלקות ה-Request/Response ששלחת
    SubmitTransactionRequest req(tx);
    SubmitTransactionResponse resp;

    if (sendAndWait(req, resp)) {
        if (resp.success && resp.isAccepted()) {
            std::cout << "[+] Transaction accepted by node!" << std::endl;
            return true;
        }
        else {
            std::cout << "[-] Rejected: " << resp.getReason() << std::endl;
        }
    }
    return false;
}

bool UserConnection::getBalance()
{
    if (!isConnected()) return false;

    GetBalanceRequest req;
    GetBalanceResponse resp;

    if (sendAndWait(req, resp)) {
        if (resp.success) {
            std::cout << "[+] the balance is:"<< resp.getBalance()<< std::endl;
            return true;
        }
        else {
            std::cout << "[-] Rejected: " << resp.error << std::endl;
        }
    }

    return false;
}

bool UserConnection::sendLoginRequest(std::string username, std::string pass, Wallet& wallet)
{
    if (!isConnected()) return false;

    LoginRequest req(username, pass);
    LoginResponse resp;

    if (sendAndWait(req, resp)) {
        if (resp.success) {
            std::cout << "successed";
            wallet = resp.getWallet();
            return true;
        }
        else {
            std::cout << "[-] Rejected: " << resp.error << std::endl;
        }
    }
    return false;
}


bool UserConnection::sendRegisterRequest(std::string username, std::string pass)
{
    if (!isConnected()) return false;

    RegisterRequest req(username, pass);
    RegisterResponse resp;

    if (sendAndWait(req, resp)) {
        if (resp.success) {
            std::cout << "successed";
            return true;
        }
        else {
            std::cout << "[-] Rejected: " << resp.error << std::endl;
        }
    }
    return false;
}





// מימוש ה-Template מהחוצב
template<typename TRequest, typename TResponse>
bool UserConnection::sendAndWait(TRequest& request, TResponse& response) {
    nlohmann::json reqJson = request.toJson();
    if (!sendJson(reqJson)) return false;

    nlohmann::json resJson;
    if (!receiveJson(resJson)) return false;

    response.fromJson(resJson);
    return true;
}

bool UserConnection::sendJson(const nlohmann::json& message) {
    std::string jsonStr = message.dump();
    uint32_t length = static_cast<uint32_t>(jsonStr.size());
    std::vector<uint8_t> packet;

    // Byte Packing - Big Endian (כמו ב-MinerConnection.cpp)
    packet.push_back((length >> 24) & 0xFF);
    packet.push_back((length >> 16) & 0xFF);
    packet.push_back((length >> 8) & 0xFF);
    packet.push_back(length & 0xFF);
    packet.insert(packet.end(), jsonStr.begin(), jsonStr.end());

    return _client->send(packet);
}

bool UserConnection::receiveJson(nlohmann::json& message) {
    std::vector<uint8_t> lengthBytes;
    if (!_client->receive(lengthBytes, 4)) return false;

    uint32_t length = (static_cast<uint32_t>(lengthBytes[0]) << 24) |
        (static_cast<uint32_t>(lengthBytes[1]) << 16) |
        (static_cast<uint32_t>(lengthBytes[2]) << 8) |
        static_cast<uint32_t>(lengthBytes[3]);

    std::vector<uint8_t> jsonBytes;
    if (!_client->receive(jsonBytes, length)) return false;

    try {
        message = nlohmann::json::parse(std::string(jsonBytes.begin(), jsonBytes.end()));
        return true;
    }
    catch (...) { return false; }
}

void UserConnection::disconnect() { if (_client) _client->disconnect(); }
bool UserConnection::isConnected() const { return _client && _client->isConnected(); }