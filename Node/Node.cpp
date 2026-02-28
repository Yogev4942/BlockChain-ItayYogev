#include "Node.h"
#include "..\Project\MessageType.h"
#include <cstring>
#include <iostream>

//class Session : public std::enable_shared_from_this<Session> {
//public:
//    Session(tcp::socket socket, Node* node) : socket_(std::move(socket)), node_(node) {}
//    void start() { read_header(); }
//
//private:
//    void read_header() {
//        auto self = shared_from_this();
//        asio::async_read(socket_, asio::buffer(header_buffer_, 5), [this, self](std::error_code ec, std::size_t) {
//            if (!ec) {
//                type_ = static_cast<MessageType>(header_buffer_[0]);
//
//                std::memcpy(&length_, &header_buffer_[1], 4);
//
//                data_buffer_.resize(length_);
//                read_body();
//            }
//            });
//    }
//
//    void read_body() {
//        auto self = shared_from_this();
//        asio::async_read(socket_, asio::buffer(data_buffer_.data(), length_), [this, self](std::error_code ec, std::size_t) {
//            if (!ec) {
//                handle_message();
//            }
//            });
//    }
//
//    void handle_message() {
//        //SWITCH CASE
//    }
//
//    tcp::socket socket_;
//    Node* node_;
//    uint8_t header_buffer_[5];
//    MessageType type_;
//    uint32_t length_;
//    std::vector<uint8_t> data_buffer_;
//};


// Constructor implementation
Node::Node(Blockchain* bc, Chainstate* cs, Mempool* mp, Storage* st,WalletManager* wm)
    : _blockchain(bc), _chainstate(cs), _mempool(mp), _storage(st), _walletmanager(wm)
{
    // Logic inside constructor stays exactly as you wrote it
}

void Node::runServer(int port) {
    _acceptor = std::make_unique<tcp::acceptor>(_io_context, tcp::endpoint(tcp::v4(), port));
    do_accept();
    _server_thread = std::thread([this]() { _io_context.run(); });
}

void Node::do_accept() {
    /*_acceptor->async_accept([this](std::error_code ec, tcp::socket socket) {
        if (!ec) std::make_shared<Session>(std::move(socket), this)->start();
        do_accept();
        });*/
}

bool Node::handleNewTransaction(const Transaction& tx) {
    // Lock mempool and storage for validation
    std::lock_guard<std::mutex> mempoolLock(_mempoolMutex);
    std::lock_guard<std::mutex> storageLock(_storageMutex);
    std::lock_guard<std::mutex> chainstateLock(_chainstateMutex);

    if (!validateTransaction(tx)) return false;

    fulltx ntx;
    ntx.tx = tx;
    ntx.fee = 0; //not using fees for this point in time
    _mempool->addTransaction(ntx);
    std::cout << "[Node Logic] Transaction validated and added to mempool." << std::endl;
    return true;
}

bool Node::handleNewBlock(const Block& b) {
    // Lock blockchain for writing
    std::lock_guard<std::mutex> blockchainLock(_blockchainMutex);
    std::lock_guard<std::mutex> mempoolLock(_mempoolMutex);
    std::lock_guard<std::mutex> chainstateLock(_chainstateMutex);
    
    if (_blockchain->validateBlock(b)) {
        std::cout << "[Node Logic] Received new block. Hash: " << b.getHash() << std::endl;
        _blockchain->addBlock(b);
        return true;
    }
    std::cout << "[Node Logic] Received Invalid block." << std::endl;
    return false;
}

bool Node::validateTransaction(const Transaction& tx) {
    // Note: Mutexes already locked by caller (handleNewTransaction)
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

MineData Node::getMiningWorkData() {
    // Lock blockchain and mempool for reading
    std::lock_guard<std::mutex> blockchainLock(_blockchainMutex);
    std::lock_guard<std::mutex> mempoolLock(_mempoolMutex);

    MineData currData;
    currData.blockHeight = _blockchain->getHeight();
    currData.difficulty = _blockchain->getDifficulty();
    currData.previousBlockHash = _blockchain->getLatestBlock().getHash();
    currData.transactions = _mempool->getAllTransactions();

    return currData; 
}

bool Node::createWallet(std::string username, std::string password) 
{
    std::lock_guard<std::mutex> walletmanagermutex(_walletmanagerMutex);
    return this->_walletmanager->createAndSave(username, password);
}

bool Node::loginIntoWallet(std::string username, std::string password,Wallet& wallet)
{
    std::lock_guard<std::mutex> walletmanagermutex(_walletmanagerMutex);
    return this->_walletmanager->loadWalletByName(username, password, wallet);
}
int Node::getUserBalance(std::string address) {
    std::lock_guard<std::mutex> chainstatemutex(_chainstateMutex);
    return this->_chainstate->calculateBalance(address);
}
