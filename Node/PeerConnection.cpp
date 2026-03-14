#include "PeerConnection.h"
#include <iostream>

std::atomic<uint64_t> PeerConnection::_idCounter{ 0 };

PeerConnection::PeerConnection(tcp::socket socket)
    : _socket(std::move(socket))
    , _lastActivity(std::chrono::steady_clock::now())
    , _id(++_idCounter)
{
}

PeerConnection::~PeerConnection()
{
    close();
}

void PeerConnection::start(MessageCallback    onMessage,
    DisconnectCallback onDisconnect)
{
    _onMessage = std::move(onMessage);
    _onDisconnect = std::move(onDisconnect);
    _connected.store(true);
    readHeader();
}

void PeerConnection::close()
{
    bool expected = true;
    if (!_connected.compare_exchange_strong(expected, false))
        return; // already closed

    asio::error_code ec;
    _socket.shutdown(tcp::socket::shutdown_both, ec);
    _socket.close(ec);
}

// ---- Send (thread-safe) -------------------------------------
void PeerConnection::send(const P2PMessage& msg)
{
    auto buf = msg.serialize();

    std::lock_guard<std::mutex> lock(_sendMutex);
    _sendQueue.push_back(std::move(buf));
    if (!_writing)
    {
        _writing = true;
        doWrite();
    }
}

// ---- Async read: step 1 — fixed 8-byte header ---------------
void PeerConnection::readHeader()
{
    auto self = shared_from_this();
    asio::async_read(_socket,
        asio::buffer(_headerBuf),
        [self](const asio::error_code& ec, std::size_t)
        {
            if (ec)
            {
                self->handleError(ec, "readHeader");
                return;
            }
            try
            {
                std::pair<P2PMessageType, uint32_t> parsed =
                    P2PMessage::parseHeader(self->_headerBuf.data());

                self->readPayload(parsed.first, parsed.second);
            }
            catch (const std::exception& e)
            {
                std::cerr << "[PeerConnection " << self->_id
                    << "] header parse error: " << e.what() << "\n";
                self->close();
                if (self->_onDisconnect)
                    self->_onDisconnect(self);
            }
        });
}

// ---- Async read: step 2 — variable-length payload -----------
void PeerConnection::readPayload(P2PMessageType type, uint32_t length)
{
    auto self = shared_from_this();
    auto payload = std::make_shared<std::vector<uint8_t>>(length);

    // Zero-length payloads (PING, PONG, etc.) skip the async_read.
    if (length == 0)
    {
        {
            std::lock_guard<std::mutex> lock(_activityMutex);
            _lastActivity = std::chrono::steady_clock::now();
        }
        P2PMessage msg{ type, {} };
        if (_onMessage)
            _onMessage(self, std::move(msg));
        readHeader();
        return;
    }

    asio::async_read(_socket,
        asio::buffer(*payload),
        [self, type, payload](const asio::error_code& ec, std::size_t)
        {
            if (ec)
            {
                self->handleError(ec, "readPayload");
                return;
            }

            {
                std::lock_guard<std::mutex> lock(self->_activityMutex);
                self->_lastActivity = std::chrono::steady_clock::now();
            }

            P2PMessage msg{ type, std::move(*payload) };
            if (self->_onMessage)
                self->_onMessage(self, std::move(msg));

            // Loop — read next message.
            self->readHeader();
        });
}

// ---- Async write: drain queue one buffer at a time ----------
void PeerConnection::doWrite()
{
    // _sendMutex must be held by caller when _writing is set to true.
    // We re-acquire inside the lambda for subsequent iterations.
    if (_sendQueue.empty())
    {
        _writing = false;
        return;
    }

    auto& front = _sendQueue.front();
    auto self = shared_from_this();

    asio::async_write(_socket,
        asio::buffer(front),
        [self](const asio::error_code& ec, std::size_t)
        {
            if (ec)
            {
                self->handleError(ec, "doWrite");
                return;
            }

            std::lock_guard<std::mutex> lock(self->_sendMutex);
            self->_sendQueue.pop_front();
            self->doWrite();
        });
}

// ---- Error handling -----------------------------------------
void PeerConnection::handleError(const asio::error_code& ec, const char* where)
{
    if (ec == asio::error::eof ||
        ec == asio::error::connection_reset ||
        ec == asio::error::operation_aborted)
    {
        // Normal disconnection — no log spam.
    }
    else
    {
        std::cerr << "[PeerConnection " << _id << "] error in "
            << where << ": " << ec.message() << "\n";
    }

    close();
    if (_onDisconnect)
        _onDisconnect(shared_from_this());
}

// ---- Activity timer -----------------------------------------
int PeerConnection::secondsSinceLastActivity() const
{
    std::lock_guard<std::mutex> lock(_activityMutex);
    auto elapsed = std::chrono::steady_clock::now() - _lastActivity;
    return static_cast<int>(
        std::chrono::duration_cast<std::chrono::seconds>(elapsed).count());
}