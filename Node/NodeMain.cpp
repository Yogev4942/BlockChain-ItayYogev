#include "Node.h"
#include <iostream>

/**
 * Entry point for the Blockchain Node application.
 * Responsibility: Initialize core systems and start the network server.
 */
int main() {
    try {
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
    }

    return 0;
}