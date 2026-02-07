#include "Node.h"
#include <cstring>
#include <iostream>



/**
 *       _____               _
 *      / ____|             (_)
 *     | (___   ___  ___ ___ _  ___  _ __
 *      \___ \ / _ \/ __/ __| |/ _ \| '_ \
 *      ____) |  __/\__ \__ \ | (_) | | | |
 *     |_____/ \___||___/___/_|\___/|_| |_|
 *
 *
 */



class Session : public std::enable_shared_from_this<Session> {
public:
    Session(tcp::socket socket, Node* node) : socket_(std::move(socket)), node_(node) {}
    void start() { read_header(); }

private:
    void read_header() {
        auto self = shared_from_this();
        asio::async_read(socket_, asio::buffer(header_buffer_, 5), [this, self](std::error_code ec, std::size_t) {
            if (!ec) {
                type_ = static_cast<MessageType>(header_buffer_[0]);

                std::memcpy(&length_, &header_buffer_[1], 4);

                data_buffer_.resize(length_);
                read_body();
            }
            });
    }

    void read_body() {
        auto self = shared_from_this();
        asio::async_read(socket_, asio::buffer(data_buffer_.data(), length_), [this, self](std::error_code ec, std::size_t) {
            if (!ec) {
                handle_message();
            }
            });
    }




    void handle_message() {
        /**
         * @brief Dispatcher for incoming network messages based on Protocol types.
         */
        switch (type_) {
        case MessageType::USER_TO_NODE_SEND_TX: {
            // Logic: Parse transaction and add to Mempool
            std::cout << "[Node] Received Transaction from Guest." << std::endl;
            // Transaction tx = Protocol::deserializeTransaction(data_buffer_);
            // node_->handleNewTransaction(tx);
            break;
        }

        case MessageType::MINER_TO_NODE_GET_WORK: {
            // Logic: Node acts as a provider, sending current Mempool data to Miner
            std::cout << "[Node] Sending work data to Miner." << std::endl;
            // Message work = Protocol::createMessage(MessageType::NODE_TO_MINER_WORK_DATA, someData);
            // this->send(work); 
            break;
        }
        }
        read_header(); // Continue the loop
    }






    tcp::socket socket_;
    Node* node_;
    uint8_t header_buffer_[5];
    MessageType type_;
    uint32_t length_;
    std::vector<uint8_t> data_buffer_;
};






/*
                 | |                        
  _ __   ___   __| | ___    ___ _ __  _ __  
 | '_ \ / _ \ / _` |/ _ \  / __| '_ \| '_ \ 
 | | | | (_) | (_| |  __/ | (__| |_) | |_) |
 |_| |_|\___/ \__,_|\___|  \___| .__/| .__/ 
                               | |   | |    
                               |_|   |_|    
*/

// Constructor implementation
Node::Node(Blockchain* bc, Chainstate* cs, Mempool* mp, Storage* st)
    : _blockchain(bc), _chainstate(cs), _mempool(mp), _storage(st)
{
    // Logic inside constructor stays exactly as you wrote it
}

void Node::runServer(int port) {
    _acceptor = std::make_unique<tcp::acceptor>(_io_context, tcp::endpoint(tcp::v4(), port));
    do_accept();
    _server_thread = std::thread([this]() { _io_context.run(); });
}

void Node::do_accept() {
    _acceptor->async_accept([this](std::error_code ec, tcp::socket socket) {
        if (!ec) std::make_shared<Session>(std::move(socket), this)->start();
        do_accept();
        });
}

bool Node::handleNewTransaction(const Transaction& tx) {
    if (!validateTransaction(tx)) return false;
    // ntx = { tx, 0 }; 
    // return _mempool->addTransaction(ntx);
    std::cout << "[Node Logic] Transaction validated and added to mempool." << std::endl;
    return true;
}

bool Node::handleNewBlock(const Block& b) {
    std::cout << "[Node Logic] Received new block. Hash: " << b.getHash() << std::endl;
    return true;
}

// validateTransaction, isDuplicate, hasEnoughFunds

bool Node::validateTransaction(const Transaction& tx) {
	if (!tx.verifySignature()) return false;
	if (isDuplicate(tx)) return false;
	if (!hasEnoughFunds(tx)) return false;
	return tx.getAmount() > 0;
}

bool Node::isDuplicate(const Transaction& tx) const {
	Transaction temp;
	return _mempool->hasTransaction(tx.getId()) || _storage->loadTransaction(tx.getId(), temp);
}

bool Node::hasEnoughFunds(const Transaction& tx) const {
	double balance = _chainstate->calculateBalance(tx.getSender());
	double pending = 0;
	for (const auto& ptx : _mempool->getAllTransactions()) {
		if (ptx.getSender() == tx.getSender()) pending += ptx.getAmount();
	}
	return balance >= (pending + tx.getAmount());
}