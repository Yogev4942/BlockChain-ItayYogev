#include "TcpServer.h"
#include <iostream>
#include <cstring>

// Platform-specific helpers
#ifdef _WIN32
static bool wsaInitialized = false;

bool TcpServer::initializeSockets() {
    if (!wsaInitialized) {
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
            return false;
        }
        wsaInitialized = true;
    }
    return true;
}

void TcpServer::cleanupSockets() {
    WSACleanup();
}

int TcpServer::closeSocket(SocketHandle sock) {
    return closesocket(sock);
}

int ClientConnection::getLastError() {
    return WSAGetLastError();
}

int ClientConnection::closeSocket(SocketHandle sock) {
    return closesocket(sock);
}

#else

bool TcpServer::initializeSockets() {
    return true;
}

void TcpServer::cleanupSockets() {
    // No cleanup needed
}

int TcpServer::closeSocket(SocketHandle sock) {
    return close(sock);
}

int ClientConnection::getLastError() {
    return errno;
}

int ClientConnection::closeSocket(SocketHandle sock) {
    return close(sock);
}

#endif

// ============ ClientConnection ============

ClientConnection::ClientConnection(SocketHandle socket, const std::string& address)
    : _socket(socket), _clientAddress(address), _connected(true)
{
    // Disable Nagle's algorithm for low latency
    int flag = 1;
    setsockopt(_socket, IPPROTO_TCP, TCP_NODELAY, (const char*)&flag, sizeof(flag));
}

ClientConnection::~ClientConnection() {
    disconnect();
}

void ClientConnection::disconnect() {
    if (_socket != INVALID_SOCKET_HANDLE) {
        closeSocket(_socket);
        _socket = INVALID_SOCKET_HANDLE;
    }
    _connected = false;
}

bool ClientConnection::send(const std::vector<uint8_t>& data) {
    if (!_connected) return false;

    size_t totalSent = 0;
    while (totalSent < data.size()) {
        int sent = ::send(_socket, (const char*)&data[totalSent],
            data.size() - totalSent, 0);
        if (sent <= 0) {
            std::cerr << "[ClientConnection] Send failed to " << _clientAddress
                << " (Error: " << getLastError() << ")" << std::endl;
            _connected = false;
            return false;
        }
        totalSent += sent;
    }
    return true;
}

bool ClientConnection::receive(std::vector<uint8_t>& data, size_t expectedSize) {
    if (!_connected) return false;

    data.resize(expectedSize);
    size_t totalReceived = 0;

    while (totalReceived < expectedSize) {
        int received = ::recv(_socket, (char*)&data[totalReceived],
            expectedSize - totalReceived, 0);
        if (received <= 0) {
            if (received == 0) {
                std::cout << "[ClientConnection] Client disconnected: " << _clientAddress << std::endl;
            }
            else {
                std::cerr << "[ClientConnection] Receive failed from " << _clientAddress
                    << " (Error: " << getLastError() << ")" << std::endl;
            }
            _connected = false;
            return false;
        }
        totalReceived += received;
    }
    return true;
}

// ============ TcpServer ============

TcpServer::TcpServer(int port)
    : _serverSocket(INVALID_SOCKET_HANDLE), _port(port), _listening(false)
{
    initializeSockets();
}

TcpServer::~TcpServer() {
    stop();
    cleanupSockets();
}

bool TcpServer::start() {
    _serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (_serverSocket == INVALID_SOCKET_HANDLE) {
        std::cerr << "[TcpServer] Failed to create socket" << std::endl;
        return false;
    }

    // Allow address reuse
    int opt = 1;
    setsockopt(_serverSocket, SOL_SOCKET, SO_REUSEADDR, (const char*)&opt, sizeof(opt));

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(_port);

    if (::bind(_serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        std::cerr << "[TcpServer] Failed to bind to port " << _port << std::endl;
        return false;
    }

    if (::listen(_serverSocket, 10) < 0) {
        std::cerr << "[TcpServer] Failed to listen on port " << _port << std::endl;
        return false;
    }

    _listening = true;
    std::cout << "[TcpServer] Listening on port " << _port << " for miners/clients" << std::endl;
    return true;
}

void TcpServer::stop() {
    if (_serverSocket != INVALID_SOCKET_HANDLE) {
        closeSocket(_serverSocket);
        _serverSocket = INVALID_SOCKET_HANDLE;
    }
    _listening = false;
}

ClientConnection* TcpServer::acceptClient() {
    if (!_listening) return nullptr;

    sockaddr_in clientAddr{};
    socklen_t clientLen = sizeof(clientAddr);

    SocketHandle clientSocket = ::accept(_serverSocket, (sockaddr*)&clientAddr, &clientLen);
    if (clientSocket == INVALID_SOCKET_HANDLE) {
        return nullptr;
    }

    char clientIp[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &clientAddr.sin_addr, clientIp, INET_ADDRSTRLEN);
    std::string clientAddress = std::string(clientIp) + ":" + std::to_string(ntohs(clientAddr.sin_port));

    std::cout << "[TcpServer] New connection from " << clientAddress << std::endl;

    return new ClientConnection(clientSocket, clientAddress);
}