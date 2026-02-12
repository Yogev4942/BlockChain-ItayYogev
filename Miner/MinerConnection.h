#pragma once
#include "TcpClient.h"
#include "..\Project\HelloRequest.h"
#include "..\Project\MineDataRequest.h"
#include "..\Project\SubmitBlockRequest.h"
#include "..\Project\HelloResponse.h"
#include "..\Project\MineDataResponse.h"
#include "..\Project\SubmitBlockResponse.h"
#include "..\Project\MineData.h"
#include "..\Project\Block.h"
#include "..\Project\json.h"
#include <memory>

struct BlockSubmitResult {
    bool accepted;
    std::string blockHash;
    std::string reason;
};

class MinerConnection {
private:
    std::unique_ptr<TcpClient> _client;
    std::string _minerId;

    // JSON protocol handling (built-in)
    bool sendJson(const nlohmann::json& message);
    bool receiveJson(nlohmann::json& message);

    template<typename TRequest, typename TResponse>
    bool sendAndWait(TRequest& request, TResponse& response);

public:
    MinerConnection(const std::string& nodeAddress, int port);
    ~MinerConnection();

    bool connect(const std::string& minerId);
    void disconnect();
    bool isConnected() const;

    bool requestWork(MineData& workOut);
    bool submitBlock(const Block& block, BlockSubmitResult& resultOut);
};