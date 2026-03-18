#include <iostream>
#include <string>
#include <iomanip>
#include <memory>
#include "../Project/Wallet.h"
#include "../Project/WalletManager.h"
#include "../Project/Transaction.h"
#include "UserConnection.h"

enum class AppState { LOGIN_SCREEN, MAIN_SCREEN, EXIT };

void clearScreen() { system("cls"); }

void printMenuLogin() {
    std::cout << "\n----------------------------------------------------" << std::endl;
    std::cout << "|                WALLET LOGIN MENU                 |" << std::endl;
    std::cout << "----------------------------------------------------" << std::endl;
    std::cout << "|  1. Login                                        |" << std::endl;
    std::cout << "|  2. Create New Wallet                            |" << std::endl;
    std::cout << "|  3. Exit                                         |" << std::endl;
    std::cout << "----------------------------------------------------" << std::endl;
    std::cout << "Enter choice: ";
}

void printMainMenu(const std::string& walletName, const std::string& pubKey) {
    std::string shortKey = (pubKey.length() > 20) ? pubKey.substr(0, 20) + "..." : pubKey;
    std::cout << "\n----------------------------------------------------" << std::endl;
    std::cout << "|  CONNECTED: " << std::left << std::setw(35) << walletName << "  |" << std::endl;
    std::cout << "|  ADDR: " << pubKey << "   |" << std::endl;
    std::cout << "----------------------------------------------------" << std::endl;
    std::cout << "|  1. Check Balance                                |" << std::endl;
    std::cout << "|  2. Send Transaction                             |" << std::endl;
    std::cout << "|  3. Logout                                       |" << std::endl;
    std::cout << "|  4. Exit                                         |" << std::endl;
    std::cout << "----------------------------------------------------" << std::endl;
    std::cout << "Enter choice: ";
}

int main() {
    clearScreen();
    Wallet currentWallet;
    std::string currentWalletName = "";
    std::unique_ptr<UserConnection> conn = nullptr;
    AppState state = AppState::LOGIN_SCREEN;
    conn = std::make_unique<UserConnection>("127.0.0.1", 8334);
    if (conn->connect())
    {
        std::cout << "Connected to Node:  127.0.0.1:8334" << std::endl;
    }
    else
    {
        std::cout << "Connection failed" << std::endl;
        system("pause");
        return 1;
    }

    while (state != AppState::EXIT) {
        clearScreen();
        if (state == AppState::LOGIN_SCREEN) {
            printMenuLogin();
            int choice; std::cin >> choice;
            if (choice == 1) {
                std::string n, p;
                std::cout << "Name: "; std::cin >> n;
                std::cout << "Pass: "; std::cin >> p;

                if (conn->sendLoginRequest(n, p, currentWallet))
                {
                    currentWalletName = n;
                    state = AppState::MAIN_SCREEN;
                }
                else {
                    std::cout << "something went wrong!\n";
                    system("pause");
                }
            }
            else if (choice == 2) {
                std::string n, p;
                std::cout << "Name: "; std::cin >> n;
                std::cout << "Pass: "; std::cin >> p;

                if (conn->sendRegisterRequest(n, p))
                {
                    std::cout << "Wallet created successfully!" << std::endl;
                    system("pause");
                }
                else {
                    std::cout << "something went wrong!\n";
                    system("pause");
                }
            }
            else if (choice == 3) state = AppState::EXIT;
        }
        else if (state == AppState::MAIN_SCREEN) {
            printMainMenu(currentWalletName, currentWallet.getPublicKey());
            int choice; std::cin >> choice;
            switch (choice) {

            case 1: {
                clearScreen();
                if (conn->getBalance(currentWallet.getPublicKey())) std::cout << "Balance retrieved!";
                else std::cout << "failed!";
                system("pause"); break;
            }

            case 2: {
                clearScreen();
                std::string to; double amt;
                std::cout << "To: "; std::cin >> to;
                std::cout << "Amount: "; std::cin >> amt;
                Transaction tx(currentWallet.getPublicKey(), to, amt, time(0), "");
                tx.computeId();
                tx.setSignature(currentWallet.signMessage(tx.getId()));
                if (conn->sendTransaction(tx)) std::cout << "Sent successfully!";
                else std::cout << "Send failed!";
                system("pause"); break;
            }
            case 3: {
                currentWallet = Wallet();
                currentWalletName = "";
                conn.reset();
                conn = std::make_unique<UserConnection>("127.0.0.1", 8334);
                conn->connect();
                state = AppState::LOGIN_SCREEN;
                break;
            }
            case 4: state = AppState::EXIT; break;
            }
        }
    }
    clearScreen();
    return 0;
}