// NetworkSession.h
#pragma once
#include "Protocol.h"
#include "..\\asio-master\\asio\\include\\asio.hpp"
#include <memory>
#include <functional>
#include <cstring>

using asio::ip::tcp;

/**
 * @class NetworkSession
 * @brief Manages a single TCP connection, handling header-based message framing.
 */
class NetworkSession : public std::enable_shared_from_this<NetworkSession> {
public:
    // Callback type for handling received messages: (session_ptr, message_object)
    using MessageHandler = std::function<void(std::shared_ptr<NetworkSession>, const Message&)>;

    NetworkSession(tcp::socket socket, MessageHandler handler)
        : _socket(std::move(socket)), _onMessage(handler) {}

    /** @brief Starts the asynchronous read loop */
    void start() { readHeader(); }

    /** @brief Serializes and sends a Message object over the socket */
    void send(const Message& msg) {
        auto buffer = Protocol::serialize(msg);
        auto self = shared_from_this();
        asio::async_write(_socket, asio::buffer(buffer), [this, self](std::error_code ec, std::size_t) {
            if (ec) _socket.close();
            });
    }

    tcp::socket& socket() { return _socket; }

private:
    /** @brief Reads the 5-byte header (1 byte type + 4 bytes payload size) */
    void readHeader() {
        auto self = shared_from_this();
        asio::async_read(_socket, asio::buffer(_headerRaw, 5), [this, self](std::error_code ec, std::size_t length) {
            if (!ec) {
                // Parse Type from the first byte
                _currentMsg.header.type = static_cast<MessageType>(_headerRaw[0]);

                // Parse Payload Size from the next 4 bytes (Little Endian)
                uint32_t pSize = 0;
                std::memcpy(&pSize, &_headerRaw[1], 4);
                _currentMsg.header.payloadSize = pSize;

                if (pSize > 0) {
                    _currentMsg.payload.resize(pSize);
                    readBody();
                }
                else {
                    _onMessage(shared_from_this(), _currentMsg);
                    readHeader(); // Listen for next message
                }
            }
            });
    }

    /** @brief Reads the payload data based on the size specified in the header */
    void readBody() {
        auto self = shared_from_this();
        asio::async_read(_socket, asio::buffer(_currentMsg.payload.data(), _currentMsg.header.payloadSize),
            [this, self](std::error_code ec, std::size_t) {
                if (!ec) {
                    _onMessage(shared_from_this(), _currentMsg);
                    readHeader(); // Return to listening for headers
                }
            });
    }

    tcp::socket _socket;
    uint8_t _headerRaw[5];
    Message _currentMsg;
    MessageHandler _onMessage;
};