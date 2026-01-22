#pragma once
#include "..\asio-master\asio\include\asio.hpp"
#include "..\Project\BlockChain.h"
#include "..\Project\Chainstate.h"
#include "..\Project\Mempool.h"
#include "..\Project\Storage.h"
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

public:
	Node(Blockchain* bc, Chainstate* cs, Mempool* mp, Storage* st);
	void bootstrap();
	void runServer(int port);
	bool handleNewTransaction(const Transaction& tx);
	Transaction unmarshalTransaction(const std::vector<uint8_t>& data);

private:
	bool validateTransaction(const Transaction& tx);
	bool isDuplicate(const Transaction& tx) const;
	bool hasEnoughFunds(const Transaction& tx) const;
	void do_accept();
};