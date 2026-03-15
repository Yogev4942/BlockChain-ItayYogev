#include "Node.h"
#include "NodeServer.h"
#include "PeerManager.h"
#include <iostream>
#include <thread>
#include <chrono>

int main()
{
    try
    {
        std::cout << "========================================" << std::endl;
        std::cout << "     BLOCKCHAIN NODE" << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << std::endl;

        // ---- Core systems -----------------------------------
        std::cout << "[Init] Initializing blockchain..." << std::endl;
        Blockchain* blockchain = new Blockchain();

        std::cout << "[Init] Initializing storage..." << std::endl;
        Storage* storage = new Storage("Blockchain.db");

        std::cout << "[Init] Initializing chainstate..." << std::endl;
        Chainstate* chainstate = new Chainstate();

        std::cout << "[Init] Initializing mempool..." << std::endl;
        Mempool* mempool = new Mempool();

        std::cout << "[Init] Creating wallet manager..." << std::endl;
        WalletManager* walletmanager = new WalletManager("walletsdb");

        std::cout << "[Init] Creating node..." << std::endl;
        Node myNode(blockchain, chainstate, mempool, storage, walletmanager);
        std::cout << std::endl;

        // ---- P2P network (port 8333) ------------------------
        // Add known seed peers here if you have bootstrap nodes.
        std::vector<std::pair<std::string, uint16_t>> seedPeers = {
            // { "192.168.1.10", 8333 },
            // { "192.168.1.11", 8333 },
        };

        std::cout << "[Network] Starting P2P network..." << std::endl;
        PeerManager peerManager(8333, 50, &myNode);
        peerManager.start(seedPeers);



        // ---- Miner/Client server (port 8334) ----------------
        std::cout << "[Network] Starting Miner/Client server..." << std::endl;
        NodeServer clientsServer(8334, &myNode,&peerManager);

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
        std::cout << "Port 8333: P2P Network  (Node <-> Node)" << std::endl;
        std::cout << "Port 8334: Miner/Client (Miner/Client <-> Node)" << std::endl;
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