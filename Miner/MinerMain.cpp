#include "MinerConnection.h"
#include <iostream>
#include <string>
#include <thread>
#include <chrono>

// Utility functions
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void printMenu() {
    std::cout << "┌──────────────────────────────────────────────────┐" << std::endl;
    std::cout << "│                   MAIN MENU                      │" << std::endl;
    std::cout << "├──────────────────────────────────────────────────┤" << std::endl;
    std::cout << "│  1. Mine single block                            │" << std::endl;
    std::cout << "│  2. Start automatic mining (continuous)          │" << std::endl;
    std::cout << "│  3. View miner status                            │" << std::endl;
    std::cout << "│  4. Disconnect from node                         │" << std::endl;
    std::cout << "│  5. Exit                                         │" << std::endl;
    std::cout << "└──────────────────────────────────────────────────┘" << std::endl;
    std::cout << std::endl;
    std::cout << "Enter choice: ";
}

void pause() {
    std::cout << std::endl;
    std::cout << "Press Enter to continue...";
    //std::cin.ignore();
    std::cin.get();
}

int main() {
    clearScreen();

    std::string minerAddress;
    std::cout << "MINER LOGIN" << std::endl;
    std::cout << "Enter your miner wallet address: ";
    std::getline(std::cin, minerAddress);

    if (minerAddress.empty()) {
        minerAddress = "default_miner_" + std::to_string(time(nullptr));
        std::cout << "  No address provided. Using: " << minerAddress << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    std::cout << "Miner address set: " << minerAddress << std::endl;
    std::cout << std::endl;

    std::string nodeHost;
    int nodePort;

    std::cout << "NODE CONNECTION" << std::endl;
    std::cout << "Enter node address (default: 127.0.0.1): ";
    std::getline(std::cin, nodeHost);

    if (nodeHost.empty()) {
        nodeHost = "127.0.0.1";
    }

    std::cout << "Enter node port (default: 8334): ";
    std::string portStr;
    std::getline(std::cin, portStr);

    if (portStr.empty()) {
        nodePort = 8334;
    }
    else {
        try {
            nodePort = std::stoi(portStr);
        }
        catch (...) {
            std::cerr << "Invalid port. Using default: 8080" << std::endl;
            nodePort = 8080;
        }
    }

    std::cout << std::endl;

    std::cout << "Connecting to " << nodeHost << ":" << nodePort << "..." << std::endl;

    MinerConnection miner(minerAddress, nodeHost, nodePort);

    if (!miner.connect()) {
        std::cerr << std::endl;
        std::cerr << "  FATAL: Could not connect to node!" << std::endl;
        std::cerr << std::endl;
        std::cerr << "Possible reasons:" << std::endl;
        std::cerr << "   Node is not running" << std::endl;
        std::cerr << "   Wrong host/port" << std::endl;
        std::cerr << "   Firewall blocking connection" << std::endl;
        std::cerr << std::endl;
        std::cerr << "Please start the node and try again." << std::endl;
        pause();
        return 1;
    }
    std::cout << std::endl;
    std::cout << "Successfully connected to node!" << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(1));

    int blocksMinedCount = 0;
    bool running = true;

    while (running && miner.isConnected()) {
        clearScreen();

        std::cout << "STATUS" << std::endl;
        std::cout << "-------------------------------------------------" << std::endl;
        std::cout << "Miner Address: " << minerAddress << std::endl;
        std::cout << "Node: " << nodeHost << ":" << nodePort << std::endl;
        std::cout << "Connection: Connected" << std::endl;
        std::cout << "Blocks Mined: " << blocksMinedCount << std::endl;
        std::cout << std::endl;

        printMenu();

        int choice;
        std::cin >> choice;
        std::cin.ignore(); // Clear newline

        std::cout << std::endl;

        switch (choice) {
        case 1: {
            // Mine single block
            std::cout << "MINING SINGLE BLOCK" << std::endl;
            std::cout << std::endl;

            if (miner.mineNextBlock()) {
                blocksMinedCount++;
            }
            pause();
            break;
        }

        case 2: {
            // Automatic mining
            std::cout << "AUTOMATIC MINING MODE" << std::endl;
            std::cout << "Mining continuously... Press Ctrl+C to stop" << std::endl;
            std::cout << std::endl;

            while (miner.isConnected()) {
                if (miner.mineNextBlock()) {
                    blocksMinedCount++;
                }
                else {
                    std::cerr << "  Mining failed, retrying in 5 seconds..." << std::endl;
                    std::this_thread::sleep_for(std::chrono::seconds(5));
                }
            }

            std::cerr << std::endl;
            std::cerr << " Connection lost!" << std::endl;
            pause();
            running = false;
            break;
        }

        case 3: {
            // View status
            std::cout << " DETAILED MINER STATUS" << std::endl;
            std::cout << "--------------------------------------------------" << std::endl;
            std::cout << "Miner Address: " << minerAddress << std::endl;
            std::cout << "Node Address: " << nodeHost << ":" << nodePort << std::endl;
            std::cout << "Connection Status: "
                << (miner.isConnected() ? " Connected" : " Disconnected")
                << std::endl;
            std::cout << "Total Blocks Mined: " << blocksMinedCount << std::endl;
            std::cout << std::endl;

            // Try to get current mining data (if available)
            if (miner.getMiner()) {
                try {
                    auto& currentData = miner.getMiner()->getCurrentMineData();
                    std::cout << "Current Work:" << std::endl;
                    std::cout << "  Block Height: " << currentData.blockHeight << std::endl;
                    std::cout << "  Difficulty: " << currentData.difficulty << std::endl;
                    std::cout << "  Transactions: " << currentData.transactions.size() << std::endl;
                }
                catch (...) {
                    std::cout << "No active mining work" << std::endl;
                }
            }

            pause();
            break;
        }

        case 4: {
            // Disconnect
            std::cout << "Disconnecting from node..." << std::endl;
            miner.disconnect();
            std::cout << "Disconnected" << std::endl;
            std::cout << std::endl;
            std::cout << "Total blocks mined this session: " << blocksMinedCount << std::endl;
            pause();
            running = false;
            break;
        }

        case 5: {
            // Exit
            std::cout << "Goodbye!" << std::endl;
            std::cout << "Total blocks mined: " << blocksMinedCount << std::endl;
            miner.disconnect();
            running = false;
            break;
        }

        default:
            std::cerr << " Invalid choice. Please try again." << std::endl;
            pause();
            break;
        }
    }

    if (!miner.isConnected() && running) {
        std::cerr << std::endl;
        std::cerr << " Connection to node lost!" << std::endl;
        std::cerr << "Total blocks mined: " << blocksMinedCount << std::endl;
        pause();
    }

    return 0;
}