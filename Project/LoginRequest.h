#pragma once
#include "IRequest.h"
#include <string>

class LoginRequest : public IRequest {
private:
    std::string _username;
    std::string _password;

public:
    LoginRequest() : IRequest(MessageType::Login_Request) {}

    LoginRequest(const std::string& username,const std::string& password)
        : IRequest(MessageType::Login_Request), _username(username),_password(_password) {
    }

    nlohmann::json toJson() const override {
        return {
            {"id", id},
            {"type", type},
            {"payload", {
                {"username", _username},
                {"password", _password},
            }}
        };
    }

    void fromJson(const nlohmann::json& j) override {
        id = j["id"];
        type = j["type"];
        if (j.contains("payload")) {
            _username = j["payload"]["username"];
            _password = j["payload"]["password"];
        }
    }

    // Getters
    const std::string& getUsername() const { return _username; }
    const std::string& getPassword() const { return _password; }
};