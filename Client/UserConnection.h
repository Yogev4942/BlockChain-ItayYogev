#pragma once
#include "TcpClient.h"
#include "../Project/Transaction.h"
#include "../Project/SubmitTransactionRequest.h"
#include "../Project/SubmitTransactionResponse.h"
#include "../Project/json.h"
#include <memory>
#include <string>
class Wallet;
class UserConnection {
private:
    std::unique_ptr<TcpClient> _client;

    // פונקציות תקשורת זהות ל-MinerConnection
    bool sendJson(const nlohmann::json& message);
    bool receiveJson(nlohmann::json& message);

    template<typename TRequest, typename TResponse>
    bool sendAndWait(TRequest& request, TResponse& response);

public:
    UserConnection(const std::string& nodeAddress, int port);
    ~UserConnection();

    bool connect();
    void disconnect();
    bool isConnected() const;

    // הפונקציה שמשתמשת ב-SubmitTransactionRequest
    bool sendTransaction(const Transaction& tx);
    bool getBalance();
    bool sendLoginRequest(std::string username, std::string pass, Wallet& wallet);

    bool sendRegisterRequest(std::string username, std::string pass);
};