#pragma once
#include "..\asio-master\asio\include\asio.hpp"
#include "P2PProtocol.h"
#include "PeerConnection.h"
#include "P2PServer.h"
#include "..\Project\Block.h"
#include "..\Project\Transaction.h"
#include <vector>
#include <unordered_map>
#include <memory>
#include <mutex>
#include <thread>
#include <atomic>
#include <string>
#include <utility>

using asio::ip::tcp;
class Node;

class PeerManager
{
public:
    PeerManager(uint16_t listenPort,
        uint32_t maxPeers,
        Node* node);
    ~PeerManager();

    // ---- Lifecycle ------------------------------------------
    void start(const std::vector<std::pair<std::string, uint16_t>>& seedPeers = {});
    void stop();

    // ---- Outbound connection --------------------------------
    // Returns false if already at maxPeers or already connected.
    bool connectToPeer(const std::string& ip, uint16_t port);

    // ---- Broadcasting (called by Node after local events) ---
    void broadcastNewBlock(const Block& b,
        std::shared_ptr<PeerConnection> except = nullptr);
    void broadcastNewTransaction(const Transaction& tx,
        std::shared_ptr<PeerConnection> except = nullptr);
    void broadcastMempool(std::shared_ptr<PeerConnection> except = nullptr);
    void broadcastNewWallet(const std::string& name, const std::string& pubkey, const std::string& enc_priv, const std::string& salt, const std::string& iv, std::shared_ptr<PeerConnection> except = nullptr);

    // ---- Status ---------------------------------------------
    uint32_t                 connectedPeerCount() const;
    std::vector<PeerInfo>    connectedPeers()     const;
    bool                     isRunning()          const { return _running.load(); }

private:
    // ---- Inbound path (P2PServer callback) ------------------
    void onInboundPeer(std::shared_ptr<PeerConnection> peer);

    // ---- Common setup for both inbound and outbound peers ---
    void setupPeer(std::shared_ptr<PeerConnection> peer);

    // ---- Central message router -----------------------------
    void onMessage(std::shared_ptr<PeerConnection> peer, P2PMessage msg);

    // ---- Per-type handlers — these mirror ClientHandler's
    void handleHandshake(std::shared_ptr<PeerConnection>, const P2PMessage&);
    void handleHandshakeAck(std::shared_ptr<PeerConnection>, const P2PMessage&);
    void handleGetPeers(std::shared_ptr<PeerConnection>, const P2PMessage&);
    void handlePeers(std::shared_ptr<PeerConnection>, const P2PMessage&);
    void handleNewBlock(std::shared_ptr<PeerConnection>, const P2PMessage&);
    void handleNewTx(std::shared_ptr<PeerConnection>, const P2PMessage&);
    void handleGetBlocks(std::shared_ptr<PeerConnection>, const P2PMessage&);
    void handleBlocks(std::shared_ptr<PeerConnection>, const P2PMessage&);
    void handleGetMempool(std::shared_ptr<PeerConnection>, const P2PMessage&);
    void handleMempool(std::shared_ptr<PeerConnection>, const P2PMessage&);
    void handlePing(std::shared_ptr<PeerConnection>, const P2PMessage&);
    void handlePong(std::shared_ptr<PeerConnection>, const P2PMessage&);
    void handleReject(std::shared_ptr<PeerConnection>, const P2PMessage&);
    void handleNewWallet(std::shared_ptr<PeerConnection> peer, const P2PMessage& msg);

    // ---- Disconnect path ------------------------------------
    void onPeerDisconnected(std::shared_ptr<PeerConnection> peer);
    void removePeer(uint64_t peerId);

    // ---- Keepalive timer ------------------------------------
    void startKeepaliveTimer();
    void onKeepalive(const asio::error_code& ec);

    // ---- Helpers --------------------------------------------
    P2PMessage buildHandshake()                                      const;
    bool       isAlreadyConnected(const std::string& ip, uint16_t port) const;

    // ---- Members --------------------------------------------
    uint16_t    _listenPort;
    uint32_t    _maxPeers;
    std::string _nodeId;   // unique string id for this node instance

    Node* _node;         

    // ASIO
    asio::io_context _io_context;
    asio::executor_work_guard<asio::io_context::executor_type> _workGuard;
    std::vector<std::thread> _ioThreads;

    // Sub-components
    std::unique_ptr<P2PServer> _server;

    // Keepalive
    asio::steady_timer _keepaliveTimer;
    static const int   KEEPALIVE_INTERVAL_SEC = 30;

    // All connected peers keyed by PeerConnection::id()
    mutable std::mutex                                         _peersMutex;
    std::unordered_map<uint64_t, std::shared_ptr<PeerConnection>> _peers;

    std::atomic<bool> _running{ false };
};
