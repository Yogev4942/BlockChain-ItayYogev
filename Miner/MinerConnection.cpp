#include "MinerConnection.h"
#include <iostream>

MinerConnection::MinerConnection(const std::string& nodeAddress, int port)
    : _client(std::make_unique<TcpClient>(nodeAddress, port))
{
}

MinerConnection::~MinerConnection() {
    disconnect();
}

bool MinerConnection::sendJson(const nlohmann::json& message) {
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

bool MinerConnection::receiveJson(nlohmann::json& message) {
    std::vector<uint8_t> lengthBytes;
    if (!_client->receive(lengthBytes, 4)) {
        return false;
    }

    uint32_t length = (static_cast<uint32_t>(lengthBytes[0]) << 24) |
        (static_cast<uint32_t>(lengthBytes[1]) << 16) |
        (static_cast<uint32_t>(lengthBytes[2]) << 8) |
        static_cast<uint32_t>(lengthBytes[3]);

    if (length == 0 || length > 10 * 1024 * 1024) {
        std::cerr << "Invalid message length: " << length << std::endl;
        return false;
    }

    std::vector<uint8_t> jsonBytes;
    if (!_client->receive(jsonBytes, length)) {
        return false;
    }

    std::string jsonStr(jsonBytes.begin(), jsonBytes.end());

    try {
        message = nlohmann::json::parse(jsonStr);
        return true;
    }
    catch (const std::exception& e) {
        std::cerr << "JSON parse error: " << e.what() << std::endl;
        return false;
    }
}

bool MinerConnection::connect(const std::string& minerId) {
    _minerId = minerId;

    if (!_client->connect()) {
        std::cerr << "Failed to connect to node" << std::endl;
        return false;
    }

    HelloRequest req(minerId);
    HelloResponse resp;

    if (!sendAndWait(req, resp)) {
        std::cerr << "Handshake failed" << std::endl;
        return false;
    }

    if (resp.isError()) {
        std::cerr << "Handshake rejected: " << resp.error << std::endl;
        return false;
    }

    std::cout << "Connected to node: " << resp.getNodeId() << std::endl;
    return true;
}

void MinerConnection::disconnect() {
    _client->disconnect();
}

bool MinerConnection::isConnected() const {
    return _client->isConnected();
}

bool MinerConnection::requestWork(MineData& workOut) {
    MineDataRequest req;
    MineDataResponse resp;

    if (!sendAndWait(req, resp)) {
        std::cerr << "Failed to get work" << std::endl;
        return false;
    }

    if (resp.isError()) {
        std::cerr << "Get work error: " << resp.error << std::endl;
        return false;
    }

    workOut = resp.getMineData();
    return true;
}

bool MinerConnection::submitBlock(const Block& block, BlockSubmitResult& resultOut) {
    SubmitBlockRequest req(block);
    SubmitBlockResponse resp;

    if (!sendAndWait(req, resp)) {
        std::cerr << "Failed to submit block" << std::endl;
        return false;
    }

    resultOut.accepted = resp.isAccepted();
    resultOut.blockHash = resp.getBlockHash();
    resultOut.reason = resp.getReason();

    return !resp.isError();
}

template<typename TRequest, typename TResponse>
bool MinerConnection::sendAndWait(TRequest& request, TResponse& response) {
    nlohmann::json reqJson = request.toJson();
    if (!sendJson(reqJson)) {
        return false;
    }

    nlohmann::json respJson;
    if (!receiveJson(respJson)) {
        return false;
    }

    response.fromJson(respJson);

    if (response.requestId != request.getId()) {
        std::cerr << "Response ID mismatch!" << std::endl;
        return false;
    }

    return true;
}