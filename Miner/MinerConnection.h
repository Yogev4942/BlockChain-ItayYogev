#pragma once
#include "TcpClient.h"
#include "..\Project\HelloRequest.h"
#include "..\Project\LoginRequest.h"
#include "..\Project\MineDataRequest.h"
#include "..\Project\SubmitBlockRequest.h"
#include "..\Project\HelloResponse.h"
#include "..\Project\LoginResponse.h"
#include "..\Project\MineDataResponse.h"
#include "..\Project\SubmitBlockResponse.h"
#include "..\Project\MineData.h"
#include "..\Project\Block.h"
#include "..\Project\json.h"
#include "Miner.h"
#include <memory>
#include <chrono>

struct BlockSubmitResult {
    bool accepted;
    std::string blockHash;
    std::string reason;
};

class MinerConnection {
private:
    std::unique_ptr<TcpClient> _client;
    std::unique_ptr<Miner> _miner;

    // JSON protocol
    bool sendJson(const nlohmann::json& message);
    bool receiveJson(nlohmann::json& message);

    template<typename TRequest, typename TResponse>
    bool sendAndWait(TRequest& request, TResponse& response);

public:
    MinerConnection(const std::string& nodeAddress, int port);
    ~MinerConnection();

    // Connection
    bool connect();
    void disconnect();
    bool isConnected() const;

    // High-level mining 
    bool mineNextBlock();

    // Lower-level operations (for manual control)
    bool requestWork(MineData& workOut);
    bool submitBlock(const Block& block, BlockSubmitResult& resultOut);

    bool loginToWallet(const std::string username, const std::string password);

    // Access miner directly
    Miner* getMiner() { return _miner.get(); }
    const Miner* getMiner() const { return _miner.get(); }
};