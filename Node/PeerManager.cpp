#include "PeerManager.h"
#include "Node.h"
#include <iostream>
#include <sstream>
#include <random>

// ---- Construction -------------------------------------------
PeerManager::PeerManager(uint16_t listenPort,
    uint32_t maxPeers,
    Node* node)
    : _listenPort(listenPort)
    , _maxPeers(maxPeers)
    , _node(node)
    , _workGuard(asio::make_work_guard(_io_context))
    , _keepaliveTimer(_io_context)
    , _running(false)
{
    // Generate a simple unique node ID from random bytes.
    std::mt19937_64 rng(std::random_device{}());
    std::ostringstream oss;
    oss << std::hex << rng();
    _nodeId = oss.str();
}

PeerManager::~PeerManager()
{
    stop();
}

// ---- Start / stop -------------------------------------------
void PeerManager::start(
    const std::vector<std::pair<std::string, uint16_t>>& seedPeers)
{
    if (_running.load())
        return;

    _running.store(true);

    // Start the P2P server for inbound connections.
    _server = std::make_unique<P2PServer>(_io_context, _listenPort);
    _server->start([this](std::shared_ptr<PeerConnection> peer)
        {
            onInboundPeer(std::move(peer));
        });

    // Spin up two io_context threads (enough for typical P2P load).
    for (int i = 0; i < 2; i++)
    {
        _ioThreads.emplace_back([this]()
            {
                try { _io_context.run(); }
                catch (const std::exception& e)
                {
                    std::cerr << "[PeerManager] io_context exception: "
                        << e.what() << "\n";
                }
            });
    }

    startKeepaliveTimer();

    // Connect to seed peers.
    for (const auto& [ip, port] : seedPeers)
        connectToPeer(ip, port);
}

void PeerManager::stop()
{
    if (!_running.exchange(false))
        return;

    _keepaliveTimer.cancel();

    if (_server)
        _server->stop();

    // Close all peers.
    {
        std::lock_guard<std::mutex> lock(_peersMutex);
        for (auto& [id, peer] : _peers)
            peer->close();
        _peers.clear();
    }

    _workGuard.reset();
    _io_context.stop();

    for (auto& t : _ioThreads)
        if (t.joinable()) t.join();
    _ioThreads.clear();
}

// ---- Outbound connection ------------------------------------
bool PeerManager::connectToPeer(const std::string& ip, uint16_t port)
{
    {
        std::lock_guard<std::mutex> lock(_peersMutex);
        if (_peers.size() >= _maxPeers)
            return false;
    }

    if (isAlreadyConnected(ip, port))
        return false;

    tcp::resolver resolver(_io_context);
    asio::error_code ec;
    auto endpoints = resolver.resolve(ip, std::to_string(port), ec);
    if (ec)
    {
        std::cerr << "[PeerManager] resolve error for " << ip << ":" << port
            << " — " << ec.message() << "\n";
        return false;
    }

    auto socket = std::make_shared<tcp::socket>(_io_context);
    asio::async_connect(*socket, endpoints,
        [this, socket, ip, port](const asio::error_code& ec,
            const tcp::endpoint&)
        {
            if (ec)
            {
                std::cerr << "[PeerManager] connect failed to "
                    << ip << ":" << port << " — " << ec.message() << "\n";
                return;
            }

            asio::ip::tcp::no_delay option(true);
            socket->set_option(option);

            auto peer = std::make_shared<PeerConnection>(std::move(*socket));
            peer->info().ip = ip;
            peer->info().listenPort = port;

            setupPeer(peer);

            std::cout << "[PeerManager] connected to " << ip << ":" << port << "\n";
        });

    return true;
}

// ---- Inbound path -------------------------------------------
void PeerManager::onInboundPeer(std::shared_ptr<PeerConnection> peer)
{
    {
        std::lock_guard<std::mutex> lock(_peersMutex);
        if (_peers.size() >= _maxPeers)
        {
            std::cout << "[PeerManager] max peers reached, rejecting inbound\n";
            peer->close();
            return;
        }
    }

    setupPeer(peer);
}

// ---- Common peer setup (inbound + outbound) -----------------
void PeerManager::setupPeer(std::shared_ptr<PeerConnection> peer)
{
    {
        std::lock_guard<std::mutex> lock(_peersMutex);
        _peers[peer->id()] = peer;
    }

    peer->start(
        [this](std::shared_ptr<PeerConnection> p, P2PMessage msg)
        {
            onMessage(std::move(p), std::move(msg));
        },
        [this](std::shared_ptr<PeerConnection> p)
        {
            onPeerDisconnected(std::move(p));
        });

    // Send our handshake immediately.
    peer->send(buildHandshake());
}

// ---- Central message router ---------------------------------
void PeerManager::onMessage(std::shared_ptr<PeerConnection> peer,
    P2PMessage msg)
{
    // Drop all non-handshake messages until handshake is complete.
    if (!peer->info().handshakeDone &&
        msg.type != P2PMessageType::HANDSHAKE &&
        msg.type != P2PMessageType::HANDSHAKE_ACK)
    {
        std::cerr << "[PeerManager] peer " << peer->id()
            << " sent data before handshake — dropping\n";
        return;
    }

    switch (msg.type)
    {
    case P2PMessageType::HANDSHAKE:     handleHandshake(peer, msg); break;
    case P2PMessageType::HANDSHAKE_ACK: handleHandshakeAck(peer, msg); break;
    case P2PMessageType::GET_PEERS:     handleGetPeers(peer, msg); break;
    case P2PMessageType::PEERS:         handlePeers(peer, msg); break;
    case P2PMessageType::NEW_BLOCK:     handleNewBlock(peer, msg); break;
    case P2PMessageType::NEW_TRANSACTION:handleNewTx(peer, msg); break;
    case P2PMessageType::GET_BLOCKS:    handleGetBlocks(peer, msg); break;
    case P2PMessageType::BLOCKS:        handleBlocks(peer, msg); break;
    case P2PMessageType::GET_MEMPOOL:   handleGetMempool(peer, msg); break;
    case P2PMessageType::MEMPOOL:       handleMempool(peer, msg); break;
    case P2PMessageType::PING:          handlePing(peer, msg); break;
    case P2PMessageType::PONG:          handlePong(peer, msg); break;
    case P2PMessageType::REJECT:        handleReject(peer, msg); break;
    case P2PMessageType::NEW_WALLET:    handleNewWallet(peer, msg); break;
    default:
        std::cerr << "[PeerManager] unknown message type from peer "
            << peer->id() << "\n";
        break;
    }
}

// ---- Handlers -----------------------------------------------

void PeerManager::handleHandshake(std::shared_ptr<PeerConnection> peer,
    const P2PMessage& msg)
{
    try
    {
        P2PHandshake hs = P2PHandshake::deserialize(msg.payload);

        peer->info().chainHeight = hs.chainHeight;
        peer->info().listenPort = hs.listenPort;
        peer->info().nodeId = hs.nodeId;

        // Reply with ACK (same payload structure, different type).
        P2PHandshake ack;
        ack.chainHeight = _node->getMiningWorkData().blockHeight; // our current height
        ack.listenPort = _listenPort;
        ack.nodeId = _nodeId;

        P2PMessage ackMsg;
        ackMsg.type = P2PMessageType::HANDSHAKE_ACK;
        ackMsg.payload = ack.serialize();
        peer->send(ackMsg);

        peer->info().handshakeDone = true;
        std::cout << "[PeerManager] handshake from peer " << peer->id()
            << " nodeId=" << hs.nodeId
            << " height=" << hs.chainHeight << "\n";

        // in handleHandshake
        uint32_t ourHeight = _node->getMiningWorkData().blockHeight;
        if (hs.chainHeight > ourHeight)
        {
            P2PGetBlocksRequest req;
            req.fromHeight = ourHeight;   // was ourHeight + 1
            req.maxCount = 500;

            P2PMessage getBlocks;
            getBlocks.type = P2PMessageType::GET_BLOCKS;
            getBlocks.payload = req.serialize();
            peer->send(getBlocks);
        }

        // Ask for their peer list.
        peer->send(makeGetPeers());
    }
    catch (const std::exception& e)
    {
        std::cerr << "[PeerManager] bad HANDSHAKE from peer "
            << peer->id() << ": " << e.what() << "\n";
        peer->close();
    }
}

void PeerManager::handleHandshakeAck(std::shared_ptr<PeerConnection> peer,
    const P2PMessage& msg)
{
    try
    {
        P2PHandshake hs = P2PHandshake::deserialize(msg.payload);

        peer->info().chainHeight = hs.chainHeight;
        peer->info().listenPort = hs.listenPort;
        peer->info().nodeId = hs.nodeId;
        peer->info().handshakeDone = true;

        std::cout << "[PeerManager] handshake ACK from peer " << peer->id()
            << " nodeId=" << hs.nodeId
            << " height=" << hs.chainHeight << "\n";

        // in handleHandshake
        uint32_t ourHeight = _node->getMiningWorkData().blockHeight;
        if (hs.chainHeight > ourHeight)
        {
            P2PGetBlocksRequest req;
            req.fromHeight = ourHeight;   // was ourHeight + 1
            req.maxCount = 500;

            P2PMessage getBlocks;
            getBlocks.type = P2PMessageType::GET_BLOCKS;
            getBlocks.payload = req.serialize();
            peer->send(getBlocks);
        }

        peer->send(makeGetPeers());
    }
    catch (const std::exception& e)
    {
        std::cerr << "[PeerManager] bad HANDSHAKE_ACK from peer "
            << peer->id() << ": " << e.what() << "\n";
        peer->close();
    }
}

void PeerManager::handleGetPeers(std::shared_ptr<PeerConnection> peer,
    const P2PMessage&)
{
    P2PPeerList list;
    {
        std::lock_guard<std::mutex> lock(_peersMutex);
        for (const auto& [id, p] : _peers)
        {
            if (p->id() == peer->id()) continue;
            if (!p->info().handshakeDone) continue;

            P2PPeerEntry entry;
            entry.ip = p->info().ip;
            entry.port = p->info().listenPort;
            list.peers.push_back(entry);

            if (list.peers.size() >= 25) break; // don't dump the whole table
        }
    }

    P2PMessage resp;
    resp.type = P2PMessageType::PEERS;
    resp.payload = list.serialize();
    peer->send(resp);
}

void PeerManager::handlePeers(std::shared_ptr<PeerConnection>,
    const P2PMessage& msg)
{
    try
    {
        P2PPeerList list = P2PPeerList::deserialize(msg.payload);
        for (const auto& entry : list.peers)
        {
            // Try connecting to any peer we don't know yet.
            connectToPeer(entry.ip, entry.port);
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "[PeerManager] bad PEERS payload: " << e.what() << "\n";
    }
}

void PeerManager::handleNewBlock(std::shared_ptr<PeerConnection> peer,
    const P2PMessage& msg)
{
    try
    {
        Block block = Block::deserialize(msg.payload);

        // Push to Node — same as ClientHandler calling _node->handleNewBlock().
        if (_node->handleNewBlock(block))
        {
            // Valid new block — gossip to all other peers.
            broadcastNewBlock(block, peer);
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "[PeerManager] bad NEW_BLOCK from peer "
            << peer->id() << ": " << e.what() << "\n";

        P2PMessage reject;
        reject.type = P2PMessageType::REJECT;
        reject.payload = std::vector<uint8_t>(e.what(),
            e.what() + strlen(e.what()));
        peer->send(reject);
    }
}

void PeerManager::handleNewTx(std::shared_ptr<PeerConnection> peer,
    const P2PMessage& msg)
{
    try
    {
        Transaction tx = Transaction::deserialize(msg.payload);

        // Push to Node — same pattern as handleSubmitTransactionRequest.
        if (_node->handleNewTransaction(tx))
        {
            // Valid new tx — gossip to all other peers.
            broadcastNewTransaction(tx, peer);
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "[PeerManager] bad NEW_TRANSACTION from peer "
            << peer->id() << ": " << e.what() << "\n";

        P2PMessage reject;
        reject.type = P2PMessageType::REJECT;
        reject.payload = std::vector<uint8_t>(e.what(),
            e.what() + strlen(e.what()));
        peer->send(reject);
    }
}

void PeerManager::handleGetBlocks(std::shared_ptr<PeerConnection> peer,
    const P2PMessage& msg)
{
    try
    {
        P2PGetBlocksRequest req = P2PGetBlocksRequest::deserialize(msg.payload);

        // Ask Node for the requested block range.
        std::vector<Block> blocks = _node->getBlockRange(req.fromHeight,
            req.maxCount);
        if (blocks.empty())
            return;

        // Serialize all blocks into one BLOCKS payload.
        // Layout: [ 4: count ][ block0 len + bytes ][ block1 len + bytes ]...
        std::vector<uint8_t> payload;

        uint32_t count = static_cast<uint32_t>(blocks.size());
        payload.push_back((count >> 24) & 0xFF);
        payload.push_back((count >> 16) & 0xFF);
        payload.push_back((count >> 8) & 0xFF);
        payload.push_back((count) & 0xFF);

        for (const auto& block : blocks)
        {
            std::vector<uint8_t> blockBytes = block.serializeData();
            uint32_t len = static_cast<uint32_t>(blockBytes.size());
            payload.push_back((len >> 24) & 0xFF);
            payload.push_back((len >> 16) & 0xFF);
            payload.push_back((len >> 8) & 0xFF);
            payload.push_back((len) & 0xFF);
            payload.insert(payload.end(), blockBytes.begin(), blockBytes.end());
        }

        P2PMessage resp;
        resp.type = P2PMessageType::BLOCKS;
        resp.payload = std::move(payload);
        peer->send(resp);
    }
    catch (const std::exception& e)
    {
        std::cerr << "[PeerManager] GET_BLOCKS error: " << e.what() << "\n";
    }
}

void PeerManager::handleBlocks(std::shared_ptr<PeerConnection> peer,
    const P2PMessage& msg)
{
    try
    {
        const uint8_t* data = msg.payload.data();
        size_t         size = msg.payload.size();

        if (size < 4)
            throw std::runtime_error("BLOCKS payload too short");

        uint32_t count =
            (uint32_t(data[0]) << 24) | (uint32_t(data[1]) << 16) |
            (uint32_t(data[2]) << 8) | uint32_t(data[3]);

        size_t offset = 4;
        for (uint32_t i = 0; i < count; i++)
        {
            if (offset + 4 > size)
                throw std::runtime_error("BLOCKS: buffer underflow at block length");

            uint32_t len =
                (uint32_t(data[offset]) << 24) |
                (uint32_t(data[offset + 1]) << 16) |
                (uint32_t(data[offset + 2]) << 8) |
                uint32_t(data[offset + 3]);
            offset += 4;

            if (offset + len > size)
                throw std::runtime_error("BLOCKS: buffer underflow at block data");

            std::vector<uint8_t> blockBytes(data + offset, data + offset + len);
            offset += len;

            Block block = Block::deserialize(blockBytes);
            _node->handleNewBlock(block); // Node handles duplicates gracefully
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "[PeerManager] bad BLOCKS from peer "
            << peer->id() << ": " << e.what() << "\n";
    }
}

void PeerManager::handleGetMempool(std::shared_ptr<PeerConnection> peer,
    const P2PMessage&)
{
    std::vector<Transaction> txs = _node->getMempoolTransactions();

    std::vector<uint8_t> payload;
    uint32_t count = static_cast<uint32_t>(txs.size());
    payload.push_back((count >> 24) & 0xFF);
    payload.push_back((count >> 16) & 0xFF);
    payload.push_back((count >> 8) & 0xFF);
    payload.push_back((count) & 0xFF);

    for (const auto& tx : txs)
    {
        auto txBytes = tx.serialize();
        uint32_t len = static_cast<uint32_t>(txBytes.size());
        payload.push_back((len >> 24) & 0xFF);
        payload.push_back((len >> 16) & 0xFF);
        payload.push_back((len >> 8) & 0xFF);
        payload.push_back((len) & 0xFF);
        payload.insert(payload.end(), txBytes.begin(), txBytes.end());
    }

    P2PMessage resp;
    resp.type = P2PMessageType::MEMPOOL;
    resp.payload = std::move(payload);
    peer->send(resp);
}

void PeerManager::handleMempool(std::shared_ptr<PeerConnection> peer,
    const P2PMessage& msg)
{
    try
    {
        const uint8_t* data = msg.payload.data();
        size_t         size = msg.payload.size();

        if (size < 4)
            throw std::runtime_error("MEMPOOL payload too short");

        uint32_t count =
            (uint32_t(data[0]) << 24) | (uint32_t(data[1]) << 16) |
            (uint32_t(data[2]) << 8) | uint32_t(data[3]);

        size_t offset = 4;
        for (uint32_t i = 0; i < count; i++)
        {
            if (offset + 4 > size)
                throw std::runtime_error("MEMPOOL: buffer underflow at tx length");

            uint32_t len =
                (uint32_t(data[offset]) << 24) |
                (uint32_t(data[offset + 1]) << 16) |
                (uint32_t(data[offset + 2]) << 8) |
                uint32_t(data[offset + 3]);
            offset += 4;

            if (offset + len > size)
                throw std::runtime_error("MEMPOOL: buffer underflow at tx data");

            std::vector<uint8_t> txBytes(data + offset, data + offset + len);
            offset += len;

            Transaction tx = Transaction::deserialize(txBytes);
            _node->handleNewTransaction(tx);
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "[PeerManager] bad MEMPOOL from peer "
            << peer->id() << ": " << e.what() << "\n";
    }
}

void PeerManager::handlePing(std::shared_ptr<PeerConnection> peer,
    const P2PMessage&)
{
    peer->send(makePong());
}

void PeerManager::handlePong(std::shared_ptr<PeerConnection>,
    const P2PMessage&)
{
    // Activity timestamp already updated by PeerConnection on receive.
}

void PeerManager::handleReject(std::shared_ptr<PeerConnection> peer,
    const P2PMessage& msg)
{
    std::string reason(msg.payload.begin(), msg.payload.end());
    std::cerr << "[PeerManager] REJECT from peer " << peer->id()
        << ": " << reason << "\n";
}

void PeerManager::handleNewWallet(std::shared_ptr<PeerConnection> peer,
    const P2PMessage& msg)
{
    try
    {
        P2PNewWallet p2pWallet = P2PNewWallet::deserialize(msg.payload);

        bool isNew = _node->saveExternalWallet(p2pWallet.name, p2pWallet.pubkey_base64, p2pWallet.enc_priv_b64, p2pWallet.salt_b64, p2pWallet.iv_b64);
        if (isNew)
        {
            // Valid new wallet that we didn't have before — gossip to all other peers.
            broadcastNewWallet(p2pWallet.name, p2pWallet.pubkey_base64, p2pWallet.enc_priv_b64, p2pWallet.salt_b64, p2pWallet.iv_b64, peer);
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "[PeerManager] bad NEW_WALLET from peer "
            << peer->id() << ": " << e.what() << "\n";

        P2PMessage reject;
        reject.type = P2PMessageType::REJECT;
        reject.payload = std::vector<uint8_t>(e.what(), e.what() + strlen(e.what()));
        peer->send(reject);
    }
}

// ---- Broadcast ----------------------------------------------
void PeerManager::broadcastNewBlock(const Block& b,
    std::shared_ptr<PeerConnection> except)
{
    P2PMessage msg;
    msg.type = P2PMessageType::NEW_BLOCK;
    msg.payload = b.serializeData();


    std::lock_guard<std::mutex> lock(_peersMutex);
    for (auto& [id, peer] : _peers)
    {
        if (!peer->info().handshakeDone) continue;
        if (except && peer->id() == except->id()) continue;
        peer->send(msg);
    }
}

void PeerManager::broadcastNewTransaction(const Transaction& tx,
    std::shared_ptr<PeerConnection> except)
{
    auto txBytes = tx.serialize();
    P2PMessage msg;
    msg.type = P2PMessageType::NEW_TRANSACTION;
    msg.payload = std::move(txBytes);

    std::lock_guard<std::mutex> lock(_peersMutex);
    for (auto& [id, peer] : _peers)
    {
        if (!peer->info().handshakeDone) continue;
        if (except && peer->id() == except->id()) continue;
        peer->send(msg);
    }
}

void PeerManager::broadcastMempool(std::shared_ptr<PeerConnection> except)
{
    std::vector<Transaction> txs = _node->getMempoolTransactions();

    std::vector<uint8_t> payload;
    uint32_t count = static_cast<uint32_t>(txs.size());
    payload.push_back((count >> 24) & 0xFF);
    payload.push_back((count >> 16) & 0xFF);
    payload.push_back((count >> 8) & 0xFF);
    payload.push_back((count) & 0xFF);

    for (size_t i = 0; i < txs.size(); i++)
    {
        std::vector<uint8_t> txBytes = txs[i].serialize();
        uint32_t len = static_cast<uint32_t>(txBytes.size());
        payload.push_back((len >> 24) & 0xFF);
        payload.push_back((len >> 16) & 0xFF);
        payload.push_back((len >> 8) & 0xFF);
        payload.push_back((len) & 0xFF);
        payload.insert(payload.end(), txBytes.begin(), txBytes.end());
    }

    P2PMessage msg;
    msg.type = P2PMessageType::MEMPOOL;
    msg.payload = std::move(payload);

    std::lock_guard<std::mutex> lock(_peersMutex);
    for (auto it = _peers.begin(); it != _peers.end(); ++it)
    {
        std::shared_ptr<PeerConnection> peer = it->second;
        if (!peer->info().handshakeDone)          continue;
        if (except && peer->id() == except->id()) continue;
        peer->send(msg);
    }
}

void PeerManager::broadcastNewWallet(const std::string& name, const std::string& pubkey, const std::string& enc_priv, const std::string& salt, const std::string& iv, std::shared_ptr<PeerConnection> except)
{
    P2PNewWallet p2pWallet;
    p2pWallet.name = name;
    p2pWallet.pubkey_base64 = pubkey;
    p2pWallet.enc_priv_b64 = enc_priv;
    p2pWallet.salt_b64 = salt;
    p2pWallet.iv_b64 = iv;

    P2PMessage msg;
    msg.type = P2PMessageType::NEW_WALLET;
    msg.payload = p2pWallet.serialize();

    std::lock_guard<std::mutex> lock(_peersMutex);
    for (auto& [id, peer] : _peers)
    {
        if (!peer->info().handshakeDone) continue;
        if (except && peer->id() == except->id()) continue;
        peer->send(msg);
    }
}

// ---- Disconnect ---------------------------------------------
void PeerManager::onPeerDisconnected(std::shared_ptr<PeerConnection> peer)
{
    std::cout << "[PeerManager] peer " << peer->id()
        << " (" << peer->info().ip << ") disconnected\n";
    removePeer(peer->id());
}

void PeerManager::removePeer(uint64_t peerId)
{
    std::lock_guard<std::mutex> lock(_peersMutex);
    _peers.erase(peerId);
}

// ---- Keepalive ----------------------------------------------
void PeerManager::startKeepaliveTimer()
{
    _keepaliveTimer.expires_after(
        std::chrono::seconds(KEEPALIVE_INTERVAL_SEC));
    _keepaliveTimer.async_wait(
        [this](const asio::error_code& ec) { onKeepalive(ec); });
}

void PeerManager::onKeepalive(const asio::error_code& ec)
{
    if (ec || !_running.load())
        return;

    std::vector<uint64_t> toEvict;
    {
        std::lock_guard<std::mutex> lock(_peersMutex);
        for (auto& [id, peer] : _peers)
        {
            if (peer->secondsSinceLastActivity() > P2P_PEER_TIMEOUT_SECONDS)
                toEvict.push_back(id);
            else
                peer->send(makePing());
        }
    }

    for (uint64_t id : toEvict)
    {
        std::shared_ptr<PeerConnection> peer;
        {
            std::lock_guard<std::mutex> lock(_peersMutex);
            auto it = _peers.find(id);
            if (it != _peers.end()) peer = it->second;
        }
        if (peer)
        {
            std::cout << "[PeerManager] evicting timed-out peer "
                << id << "\n";
            peer->close();
        }
    }

    startKeepaliveTimer();
}

// ---- Helpers ------------------------------------------------
P2PMessage PeerManager::buildHandshake() const
{
    P2PHandshake hs;
    hs.chainHeight = _node->getMiningWorkData().blockHeight;
    hs.listenPort = _listenPort;
    hs.nodeId = _nodeId;

    P2PMessage msg;
    msg.type = P2PMessageType::HANDSHAKE;
    msg.payload = hs.serialize();
    return msg;
}

bool PeerManager::isAlreadyConnected(const std::string& ip,
    uint16_t port) const
{
    std::lock_guard<std::mutex> lock(_peersMutex);
    for (const auto& [id, peer] : _peers)
    {
        if (peer->info().ip == ip &&
            peer->info().listenPort == port)
            return true;
    }
    return false;
}

uint32_t PeerManager::connectedPeerCount() const
{
    std::lock_guard<std::mutex> lock(_peersMutex);
    return static_cast<uint32_t>(_peers.size());
}

std::vector<PeerInfo> PeerManager::connectedPeers() const
{
    std::lock_guard<std::mutex> lock(_peersMutex);
    std::vector<PeerInfo> result;
    result.reserve(_peers.size());
    for (const auto& [id, peer] : _peers)
        result.push_back(peer->info());
    return result;
}
