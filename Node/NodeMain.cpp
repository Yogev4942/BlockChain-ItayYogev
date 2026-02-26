#include "Node.h"
#include <iostream>
#include "NodeServer.h"

/**
 * Entry point for the Blockchain Node application.
 * Responsibility: Initialize core systems and start the network server.
 */
int main() {
    /*try {
        std::cout << "========= Blockchain Node Starting =========" << std::endl;

        // 1. Initialize the Blockchain (In-memory vector based)
        // Matches your class constructor: Blockchain()
        Blockchain* blockchain = new Blockchain();

        // 2. Initialize persistent storage (Database) 
        // Note: Used by Node but not by the Blockchain class directly
        Storage* storage = new Storage("Blockchain.db");

        // 3. Initialize the global state (UTXOs/Balances)
        Chainstate* chainstate = new Chainstate();

        // 4. Initialize the transaction memory pool
        Mempool* mempool = new Mempool();

        // 5. Create the Node instance
        // Passing all components as required by your Node constructor
        Node myNode(blockchain, chainstate, mempool, storage);

        // 6. Start the TCP server on port 8080
        int server_port = 8080;
        std::cout << "[Network] Node is listening on port: " << server_port << std::endl;
        myNode.runServer(server_port);

        // 7. Keep the main thread alive
        while (true) {
            std::this_thread::sleep_for(std::chrono::hours(1));
        }
    }
    catch (const std::exception& e) {
        std::cerr << "[CRITICAL ERROR] Node failed to start: " << e.what() << std::endl;
        return 1;
    }*/

    try {
        std::cout << "========================================" << std::endl;
        std::cout << "     BLOCKCHAIN NODE" << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << std::endl;

        // Initialize core systems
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
        Node myNode(blockchain, chainstate, mempool, storage,walletmanager);
        std::cout << std::endl;

        // Start P2P network (port 8080)
        std::cout << "[Network] Starting P2P network (ASIO)..." << std::endl;
        myNode.runServer(8080);
        std::cout << "[Network] P2P network listening on port 8080" << std::endl;

        // Start Miner/Client server (port 8334)
        std::cout << "[Network] Starting Miner/Client server..." << std::endl;
        NodeServer minerServer(8334, &myNode);

        if (!minerServer.start()) {
            std::cerr << "[FATAL] Failed to start miner server!" << std::endl;
            return 1;
        }

        std::cout << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << "          NODE IS RUNNING" << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << "Port 8080: P2P Network (Node <-> Node)" << std::endl;
        std::cout << "Port 8334: Miner/Client Server (Miner/Client <-> Node)" << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << std::endl;

        // Status monitoring
        while (true) {
            std::this_thread::sleep_for(std::chrono::seconds(10));

            std::cout << "[Status] Height: " << blockchain->getHeight()
                << " | Miners: " << minerServer.getClientCount()
                << " | Mempool: " << mempool->getAllTransactions().capacity() << " txs"
                << std::endl;
        }

    }
    catch (const std::exception& e) {
        std::cerr << "[FATAL] " << e.what() << std::endl;
        return 1;
    }

    return 0;
}