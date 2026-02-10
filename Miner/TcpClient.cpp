#include "TcpClient.h"
#include <iostream>

TcpClient::TcpClient(const std::string& host, int port)
    : _socket(INVALID_SOCKET_HANDLE), _host(host), _port(port), _connected(false)
{
#ifdef _WIN32
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
#endif
}

TcpClient::~TcpClient() {
    disconnect();
#ifdef _WIN32
    WSACleanup();
#endif
}

bool TcpClient::connect() {
    _socket = socket(AF_INET, SOCK_STREAM, 0);
    if (_socket == INVALID_SOCKET_HANDLE) {
        std::cerr << "Failed to create socket" << std::endl;
        return false;
    }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(_port);
    if (inet_pton(AF_INET, _host.c_str(), &serverAddr.sin_addr) <= 0) {
        std::cerr << "Invalid address: " << _host << std::endl;
        return false;
    }

    if (::connect(_socket, (sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        std::cerr << "Failed to connect to " << _host << ":" << _port << std::endl;
        return false;
    }

    int flag = 1;
    setsockopt(_socket, IPPROTO_TCP, TCP_NODELAY, (const char*)&flag, sizeof(flag));

    _connected = true;
    std::cout << "Connected to " << _host << ":" << _port << std::endl;
    return true;
}

void TcpClient::disconnect() {
    if (_socket != INVALID_SOCKET_HANDLE) {
#ifdef _WIN32
        closesocket(_socket);
#else
        close(_socket);
#endif
        _socket = INVALID_SOCKET_HANDLE;
    }
    _connected = false;
}

bool TcpClient::send(const std::vector<uint8_t>& data) {
    if (!_connected) return false;

    size_t totalSent = 0;
    while (totalSent < data.size()) {
        int sent = ::send(_socket, (const char*)&data[totalSent],
            data.size() - totalSent, 0);
        if (sent <= 0) {
            std::cerr << "Send failed" << std::endl;
            _connected = false;
            return false;
        }
        totalSent += sent;
    }
    return true;
}

bool TcpClient::receive(std::vector<uint8_t>& data, size_t expectedSize) {
    if (!_connected) return false;

    data.resize(expectedSize);
    size_t totalReceived = 0;

    while (totalReceived < expectedSize) {
        int received = ::recv(_socket, (char*)&data[totalReceived],
            expectedSize - totalReceived, 0);
        if (received <= 0) {
            std::cerr << "Receive failed" << std::endl;
            _connected = false;
            return false;
        }
        totalReceived += received;
    }
    return true;
}

bool TcpClient::setReceiveTimeout(int milliseconds) {
#ifdef _WIN32
    DWORD timeout = milliseconds;
    return setsockopt(_socket, SOL_SOCKET, SO_RCVTIMEO,
        (const char*)&timeout, sizeof(timeout)) == 0;
#else
    struct timeval tv;
    tv.tv_sec = milliseconds / 1000;
    tv.tv_usec = (milliseconds % 1000) * 1000;
    return setsockopt(_socket, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) == 0;
#endif
}
