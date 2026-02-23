#include "UserConnection.h"
#include "../Project/HelloRequest.h"
#include "../Project/HelloResponse.h"
#include <iostream>

UserConnection::UserConnection(const std::string& userAddress, const std::string& nodeAddress, int port)
    : _client(std::make_unique<TcpClient>(nodeAddress, port)), _IdUser(userAddress) {}

UserConnection::~UserConnection() { disconnect(); }

bool UserConnection::connect() {
    if (!_client->connect()) return false;

    HelloRequest req(_IdUser);
    if (!sendJson(req.toJson())) return false;

    nlohmann::json resJson;
    if (!receiveJson(resJson)) return false;

    HelloResponse resp;
    resp.fromJson(resJson);

    if (resp.success) {
        std::cout << "[+] Connected to Node: " << resp.getNodeId() << std::endl;
        return true;
    }
    return false;
}

bool UserConnection::sendTransaction(const Transaction& tx) {
    if (!isConnected()) return false;

    nlohmann::json msg = {
        {"type", "TRANSACTION_REQUEST"},
        {"payload", {
            {"sender", tx.getSender()},
            {"receiver", tx.getReciever()},
            {"amount", tx.getAmount()},
            {"timestamp", tx.getTimestamp()},
            {"signature", tx.getSignature()},
            {"id", tx.getId()}
        }}
    };
    return sendJson(msg);
}

// לוגיקת שליחת JSON בדיוק כמו ב-MinerConnection
bool UserConnection::sendJson(const nlohmann::json& message) {
    std::string jsonStr = message.dump();
    uint32_t length = static_cast<uint32_t>(jsonStr.size());
    std::vector<uint8_t> packet;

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

void UserConnection::disconnect() { _client->disconnect(); }
bool UserConnection::isConnected() const { return _client->isConnected(); }