#pragma once
#include "TcpClient.h"
#include "../Project/Transaction.h"
#include "../Project/json.h"
#include <memory>
#include <string>

class UserConnection {
private:
    std::unique_ptr<TcpClient> _client;
    std::string _IdUser; // מזהה המשתמש (המפתח הציבורי)

    bool sendJson(const nlohmann::json& message);
    bool receiveJson(nlohmann::json& message);

public:
    // בנאי עם 3 פרמטרים - פותר את שגיאה C2661
    UserConnection(const std::string& userAddress, const std::string& nodeAddress, int port);
    ~UserConnection();

    bool connect();
    void disconnect();
    bool isConnected() const;

};