#pragma once
#include "..\asio-master\asio\include\asio.hpp" 
#include "..\Project\BlockChain.h"
#include "..\Project\Chainstate.h"
#include "..\Project\Mempool.h"
#include "..\Project\Storage.h"
#include "..\Project\Transaction.h"
#include "..\Project\Block.h"
#include "..\Project\WalletManager.h"
#include "..\Project\MineData.h"
#include <iostream>
#include <vector>
#include <memory>
#include <thread>
#include <mutex>

using asio::ip::tcp;

class Node {
private:
    Chainstate* _chainstate;
    Blockchain* _blockchain;
    Mempool* _mempool;
    Storage* _storage;
    WalletManager* _walletmanager;

    asio::io_context _io_context;
    std::unique_ptr<tcp::acceptor> _acceptor;
    std::thread _server_thread;

    mutable std::mutex _blockchainMutex;
    mutable std::mutex _mempoolMutex;
    mutable std::mutex _chainstateMutex;
    mutable std::mutex _storageMutex;
    mutable std::mutex _walletmanagerMutex;

    bool validateTransaction(const Transaction& tx);
    bool isDuplicate(const Transaction& tx) const;
    bool hasEnoughFunds(const Transaction& tx) const;

    void do_accept();

public:
    Node(Blockchain* bc, Chainstate* cs, Mempool* mp, Storage* st,WalletManager* wm);

    void runServer(int port);
    //handling client
    bool handleNewTransaction(const Transaction& tx);
    bool createWallet(std::string username, std::string password);
    bool loginIntoWallet(std::string username, std::string password, Wallet& wallet);
    int getUserBalance(std::string address);
    //handling miner
    bool handleNewBlock(const Block& b);
    MineData getMiningWorkData();
};