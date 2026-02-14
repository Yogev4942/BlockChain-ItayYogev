#pragma once

// Networking
#include "..\asio-master\asio\include\asio.hpp" 

#include "BlockChain.h"
#include "Chainstate.h"
#include "Mempool.h"
#include "Storage.h"
#include "Transaction.h"
#include "Block.h"
#include "Protocol.h"
#include "..\Project\MineData.h"
#include <iostream>
#include <vector>
#include <memory>
#include <thread>

using asio::ip::tcp;

class Node {
private:
    Chainstate* _chainstate;
    Blockchain* _blockchain;
    Mempool* _mempool;
    Storage* _storage;

    asio::io_context _io_context;
    std::unique_ptr<tcp::acceptor> _acceptor;
    std::thread _server_thread;

    bool validateTransaction(const Transaction& tx);
    bool isDuplicate(const Transaction& tx) const;
    bool hasEnoughFunds(const Transaction& tx) const;
    void do_accept();

public:
    Node(Blockchain* bc, Chainstate* cs, Mempool* mp, Storage* st);

    void runServer(int port);
    bool handleNewTransaction(const Transaction& tx);
    bool handleNewBlock(const Block& b);
    MineData getMiningWorkData();
};