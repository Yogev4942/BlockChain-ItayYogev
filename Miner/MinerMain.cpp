#include "MinerConnection.h"
#include <iostream>
#include <string>
#include <thread>
#include <chrono>

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void printMenu(const std::string& minerAddress, const std::string& nodeHost,
    int nodePort, int blocksMinedCount)
{
    std::cout << "STATUS" << std::endl;
    std::cout << "-------------------------------------------------" << std::endl;
    std::cout << "Miner Address : " << minerAddress << std::endl;
    std::cout << "Node          : " << nodeHost << ":" << nodePort << std::endl;
    std::cout << "Blocks Mined  : " << blocksMinedCount << std::endl;
    std::cout << "-------------------------------------------------" << std::endl;
    std::cout << "|  1. Mine single block                         |" << std::endl;
    std::cout << "|  2. Start automatic mining (continuous)       |" << std::endl;
    std::cout << "|  3. View miner status                         |" << std::endl;
    std::cout << "|  4. Disconnect from node                      |" << std::endl;
    std::cout << "|  5. Exit                                      |" << std::endl;
    std::cout << "-------------------------------------------------" << std::endl;
    std::cout << "Enter choice: ";
}

void pause() {
    std::cout << std::endl << "Press Enter to continue...";
    std::cin.get();
}

int main()
{
    clearScreen();

    // ---- Node connection ------------------------------------
    std::string nodeHost;
    int nodePort;

    std::cout << "NODE CONNECTION" << std::endl;
    std::cout << "Enter node address (default: 127.0.0.1): ";
    std::getline(std::cin, nodeHost);
    if (nodeHost.empty()) nodeHost = "127.0.0.1";

    std::cout << "Enter node port (default: 8334): ";
    std::string portStr;
    std::getline(std::cin, portStr);
    if (portStr.empty())
        nodePort = 8334;
    else
    {
        try { nodePort = std::stoi(portStr); }
        catch (...) {
            std::cerr << "Invalid port, using default 8334" << std::endl;
            nodePort = 8334;
        }
    }

    std::cout << std::endl << "Connecting to " << nodeHost << ":" << nodePort << "..." << std::endl;

    MinerConnection miner(nodeHost, nodePort);
    if (!miner.connect())
    {
        std::cerr << "FATAL: Could not connect to node!" << std::endl;
        pause();
        return 1;
    }

    std::cout << "Successfully connected to node!" << std::endl << std::endl;

    // ---- Login ----------------------------------------------
    std::string minerAddress = "";
    bool loggedIn = false;

    while (!loggedIn)
    {
        clearScreen();
        std::cout << "----------------------------------------------------" << std::endl;
        std::cout << "|                MINER LOGIN MENU                  |" << std::endl;
        std::cout << "----------------------------------------------------" << std::endl;
        std::cout << "|  1. Login                                        |" << std::endl;
        std::cout << "|  2. Exit                                         |" << std::endl;
        std::cout << "----------------------------------------------------" << std::endl;
        std::cout << "Enter choice: ";

        int choice;
        std::cin >> choice;
        std::cin.ignore();

        if (choice == 1)
        {
            std::string username, password;
            std::cout << "Username: "; std::getline(std::cin, username);
            std::cout << "Password: "; std::getline(std::cin, password);

            if (miner.loginToWallet(username, password))
            {
                minerAddress = miner.getMiner()->getMinerAddress();
                std::cout << "Login successful!" << std::endl;
                loggedIn = true;
                std::this_thread::sleep_for(std::chrono::seconds(1));
            }
            else
            {
                std::cout << "Login failed, please try again." << std::endl;
                pause();
            }
        }
        else if (choice == 2)
        {
            miner.disconnect();
            return 0;
        }
    }

    // ---- Main mining loop -----------------------------------
    int  blocksMinedCount = 0;
    bool running = true;

    while (running && miner.isConnected())
    {
        clearScreen();
        printMenu(minerAddress, nodeHost, nodePort, blocksMinedCount);

        int choice;
        std::cin >> choice;
        std::cin.ignore();

        std::cout << std::endl;

        switch (choice)
        {
        case 1: {
            std::cout << "MINING SINGLE BLOCK" << std::endl << std::endl;
            if (miner.mineNextBlock())
                blocksMinedCount++;
            pause();
            break;
        }

        case 2: {
            std::cout << "AUTOMATIC MINING — Press Ctrl+C to stop" << std::endl << std::endl;
            while (miner.isConnected())
            {
                if (miner.mineNextBlock())
                    blocksMinedCount++;
                else
                {
                    std::cerr << "Mining failed, retrying in 5 seconds..." << std::endl;
                    std::this_thread::sleep_for(std::chrono::seconds(5));
                }
            }
            std::cerr << "Connection lost!" << std::endl;
            pause();
            running = false;
            break;
        }

        case 3: {
            std::cout << "DETAILED MINER STATUS" << std::endl;
            std::cout << "--------------------------------------------------" << std::endl;
            std::cout << "Miner Address : " << minerAddress << std::endl;
            std::cout << "Node          : " << nodeHost << ":" << nodePort << std::endl;
            std::cout << "Connection    : " << (miner.isConnected() ? "Connected" : "Disconnected") << std::endl;
            std::cout << "Blocks Mined  : " << blocksMinedCount << std::endl;

            if (miner.getMiner())
            {
                try
                {
                    auto& currentData = miner.getMiner()->getCurrentMineData();
                    std::cout << "Current Work  :" << std::endl;
                    std::cout << "  Block Height  : " << currentData.blockHeight << std::endl;
                    std::cout << "  Difficulty    : " << currentData.difficulty << std::endl;
                    std::cout << "  Transactions  : " << currentData.transactions.size() << std::endl;
                }
                catch (...) { std::cout << "No active mining work" << std::endl; }
            }
            pause();
            break;
        }

        case 4: {
            std::cout << "Disconnecting..." << std::endl;
            miner.disconnect();
            std::cout << "Disconnected. Blocks mined this session: " << blocksMinedCount << std::endl;
            pause();
            running = false;
            break;
        }

        case 5: {
            std::cout << "Goodbye! Total blocks mined: " << blocksMinedCount << std::endl;
            miner.disconnect();
            running = false;
            break;
        }

        default:
            std::cerr << "Invalid choice." << std::endl;
            pause();
            break;
        }
    }

    if (!miner.isConnected() && running)
    {
        std::cerr << "Connection to node lost! Blocks mined: " << blocksMinedCount << std::endl;
        pause();
    }

    return 0;
}