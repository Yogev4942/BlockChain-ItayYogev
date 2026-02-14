#pragma once
#include <string>
#include <vector>
#include <cstdint>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
typedef SOCKET SocketHandle;
#define INVALID_SOCKET_HANDLE INVALID_SOCKET
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>
typedef int SocketHandle;
#define INVALID_SOCKET_HANDLE -1
#endif

// Represents one connected miner/client
class ClientConnection {
private:
    SocketHandle _socket;
    std::string _clientAddress;
    bool _connected;

    static int closeSocket(SocketHandle sock);
    static int getLastError();

public:
    ClientConnection(SocketHandle socket, const std::string& address);
    ~ClientConnection();

    bool send(const std::vector<uint8_t>& data);
    bool receive(std::vector<uint8_t>& data, size_t expectedSize);

    void disconnect();
    bool isConnected() const { return _connected; }
    std::string getAddress() const { return _clientAddress; }
};

// TCP server
class TcpServer {
private:
    SocketHandle _serverSocket;
    int _port;
    bool _listening;

    static bool initializeSockets();
    static void cleanupSockets();
    static int closeSocket(SocketHandle sock);

public:
    TcpServer(int port);
    ~TcpServer();

    bool start();
    void stop();
    ClientConnection* acceptClient();

    bool isListening() const { return _listening; }
    int getPort() const { return _port; }
};