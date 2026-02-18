#include "MinerConnection.h"
#include <iostream>

MinerConnection::MinerConnection(const std::string& minerAddress, const std::string& nodeAddress, int port)
    : _client(std::make_unique<TcpClient>(nodeAddress, port)),
    _miner(std::make_unique<Miner>(minerAddress)),
    _minerId(minerAddress)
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

bool MinerConnection::connect() {
    if (!_client->connect()) {
        std::cerr << "Failed to connect to node" << std::endl;
        return false;
    }

    HelloRequest req(_minerId);
    HelloResponse resp;

    if (!sendAndWait(req, resp)) {
        std::cerr << "Handshake failed" << std::endl;
        disconnect();
        return false;
    }

    if (resp.isError()) {
        std::cerr << "Handshake rejected: " << resp.error << std::endl;
        disconnect();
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

bool MinerConnection::mineNextBlock() {

    // Step 1: Request work
    std::cout << "Requesting work from node..." << std::endl;
    MineData work;
    if (!requestWork(work)) {
        std::cerr << "Failed to get work" << std::endl;
        return false;
    }

    std::cout << "   Received work:" << std::endl;
    std::cout << "   Block Height: " << work.blockHeight << std::endl;
    std::cout << "   Difficulty: " << work.difficulty << std::endl;
    std::cout << "   Transactions: " << work.transactions.size() << std::endl;
    std::cout << std::endl;

    _miner->setMineData(work);

    // Step 3: Build block
    std::cout << "Building block #" << work.blockHeight << "..." << std::endl;
    _miner->constructBlock(); 
    std::cout << "Block constructed" << std::endl;
    std::cout << std::endl;

    // Step 4: Mine (Proof of Work)
    std::cout << "Mining block (difficulty " << work.difficulty << ")..." << std::endl;
    auto startTime = std::chrono::high_resolution_clock::now();

    _miner->mineBlock();

    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);
    std::cout << "Mining completed in " << duration.count() << "ms" << std::endl;
    std::cout << std::endl;

    // Step 5: Validate our own work
    std::cout << "Validating block..." << std::endl;
    if (!_miner->validateBlock()) {
        std::cerr << "Self-validation failed!" << std::endl;
        std::cerr << "   This is a bug in the miner code." << std::endl;
        return false;
    }
    std::cout << "Block validated" << std::endl;
    std::cout << std::endl;

    // Step 6: Submit to node
    std::cout << "Submitting block to node..." << std::endl;
    BlockSubmitResult result;
    if (!submitBlock(_miner->getMinedBlock(), result)) {  
        std::cerr << "  Failed to submit (network error)" << std::endl;
        return false;
    }

    // Step 7: Report result
    std::cout << std::endl;
    if (result.accepted) {
        std::cout << "  BLOCK ACCEPTED!" << std::endl;
        std::cout << "  - Block Hash: " << result.blockHash << std::endl;
    }
    else {
        std::cout << "  Block rejected: " << result.reason << std::endl;
        std::cout << "   (Likely someone else mined the block first)" << std::endl;
    }
    std::cout << std::endl;

    return result.accepted;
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