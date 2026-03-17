#include "..\Node\Node.h"
#include "..\Node\NodeServer.h"
#include "..\Node\PeerManager.h"
#include <iostream>
#include <thread>
#include <chrono>

int main(int argc, char* argv[])
{
    // Usage: Node.exe <p2p_port> <client_port> [seed_ip] [seed_p2p_port]
    //
    // Genesis node:        Node.exe 8333 8334
    // Second node same PC: Node.exe 8335 8336 127.0.0.1 8333

    uint16_t p2pPort = 8081; //8333->8334..
    uint16_t clientPort = 8335; //8080->8081
    std::string seedIp = "";
    uint16_t seedPort = 0;

    if (argc >= 3)
    {
        p2pPort = static_cast<uint16_t>(std::atoi(argv[1]));
        clientPort = static_cast<uint16_t>(std::atoi(argv[2]));
    }
    if (argc >= 5)
    {
        seedIp = argv[3];
        seedPort = static_cast<uint16_t>(std::atoi(argv[4]));
    }

    try
    {
        std::cout << "========================================" << std::endl;
        std::cout << "     BLOCKCHAIN NODE" << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << "P2P    port : " << p2pPort << std::endl;
        std::cout << "Client port : " << clientPort << std::endl;
        std::cout << std::endl;

        // ---- Core systems -----------------------------------
        std::cout << "[Init] Initializing blockchain..." << std::endl;
        Blockchain* blockchain = new Blockchain();

        // Each instance gets its own DB files so they don't collide on same PC
        std::string dbName = "Blockchain_" + std::to_string(p2pPort) + ".db";
        std::string walletName = "wallets_" + std::to_string(p2pPort);

        std::cout << "[Init] Initializing storage..." << std::endl;
        Storage* storage = new Storage(dbName);
        std::cout << "[Init] Initializing chainstate..." << std::endl;
        Chainstate* chainstate = new Chainstate();
        std::cout << "[Init] Initializing mempool..." << std::endl;
        Mempool* mempool = new Mempool();
        std::cout << "[Init] Creating wallet manager..." << std::endl;
        WalletManager* walletmanager = new WalletManager(walletName);
        std::cout << "[Init] Creating node..." << std::endl;
        Node myNode(blockchain, chainstate, mempool, storage, walletmanager);
        std::cout << std::endl;

        // ---- Seed peers -------------------------------------
        std::vector<std::pair<std::string, uint16_t>> seedPeers;
        if (!seedIp.empty() && seedPort != 0)
            seedPeers.push_back({ seedIp, seedPort });

        // ---- P2P network ------------------------------------
        std::cout << "[Network] Starting P2P network on port " << p2pPort << "..." << std::endl;
        PeerManager peerManager(p2pPort, 50, &myNode);
        peerManager.start(seedPeers);

        // ---- Genesis or sync --------------------------------
        if (seedPeers.empty())
        {
            std::cout << "[Init] No seed peers, starting as genesis node..." << std::endl;
            blockchain->createGenesisBlock();
            std::cout << "[Init] Genesis block created." << std::endl;
        }
        else
        {
            std::cout << "[Init] Waiting for peer connection..." << std::endl;
            int waited = 0;
            while (peerManager.connectedPeerCount() == 0 && waited < 10)
            {
                std::this_thread::sleep_for(std::chrono::seconds(1));
                waited++;
            }

            if (peerManager.connectedPeerCount() == 0)
            {
                std::cout << "[Init] No peers responded, starting as genesis node..." << std::endl;
                blockchain->createGenesisBlock();
            }
            else
            {
                std::cout << "[Init] Connected to " << peerManager.connectedPeerCount()
                    << " peer(s), syncing..." << std::endl;
            }
        }

        // ---- Miner/Client server ----------------------------
        std::cout << "[Network] Starting Miner/Client server on port " << clientPort << "..." << std::endl;
        NodeServer clientsServer(clientPort, &myNode, &peerManager);
        if (!clientsServer.start())
        {
            std::cerr << "[FATAL] Failed to start miner/client server!" << std::endl;
            return 1;
        }

        // ---- Running ----------------------------------------
        std::cout << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << "          NODE IS RUNNING" << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << "Port " << p2pPort << ": P2P Network  (Node <-> Node)" << std::endl;
        std::cout << "Port " << clientPort << ": Miner/Client (Miner/Client <-> Node)" << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << std::endl;

        // ---- Status loop ------------------------------------
        while (true)
        {
            std::this_thread::sleep_for(std::chrono::seconds(10));
            std::cout << "[Status]"
                << " Height: " << blockchain->getHeight()
                << " | Miners: " << clientsServer.getClientCount()
                << " | Peers: " << peerManager.connectedPeerCount()
                << " | Mempool: " << mempool->getAllTransactions().size() << " txs"
                << std::endl;
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "[FATAL] " << e.what() << std::endl;
        return 1;
    }

    return 0;
}