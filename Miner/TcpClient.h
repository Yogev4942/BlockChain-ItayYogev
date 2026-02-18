#pragma once
#include <string>
#include <vector>
#include <cstdint>
//Using either widnows or linux's API accordingly (so code will be able to run on either OS)
#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
typedef SOCKET SocketHandle;
#define INVALID_SOCKET_HANDLE INVALID_SOCKET
#else 
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
typedef int SocketHandle;
#define INVALID_SOCKET_HANDLE -1
#endif

// Client-only socket (what Miner needs)
class TcpClient {
private:
    SocketHandle _socket;
    std::string _host;
    int _port;
    bool _connected;

public:
    TcpClient(const std::string& host, int port);
    ~TcpClient();

    // Client operations only
    bool connect();
    void disconnect();

    bool send(const std::vector<uint8_t>& data);
    bool receive(std::vector<uint8_t>& data, size_t expectedSize);

    bool setReceiveTimeout(int milliseconds);

    bool isConnected() const { return _connected; }
};