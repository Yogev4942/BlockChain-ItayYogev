#include "Node.h"
#include "..\Project\MessageType.h"
#include <cstring>
#include <iostream>


// Constructor implementation
Node::Node(Blockchain* bc, Chainstate* cs, Mempool* mp, Storage* st,WalletManager* wm)
    : _blockchain(bc), _chainstate(cs), _mempool(mp), _storage(st), _walletmanager(wm)
{
    // Logic inside constructor stays exactly as you wrote it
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

bool Node::handleNewBlock(const Block& b)
{
    std::lock_guard<std::mutex> blockchainLock(_blockchainMutex);
    std::lock_guard<std::mutex> mempoolLock(_mempoolMutex);
    std::lock_guard<std::mutex> chainstateLock(_chainstateMutex);

    if (_blockchain->validateBlock(b))
    {
        std::cout << "[Node Logic] Received new block. Hash: " << b.getHash() << std::endl;
        _blockchain->addBlock(b);
        _chainstate->updateUTXO(b);

        // Remove every tx included in this block from the mempool
        const std::vector<Transaction>& txs = b.getTransactions();
        for (size_t i = 0; i < txs.size(); i++)
            _mempool->removeTransaction(txs[i].getId());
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
    currData.blockHeight = _blockchain->getHeight() + 1;
    currData.difficulty = _blockchain->getDifficulty();
    currData.previousBlockHash = _blockchain->getLatestBlock().getHash();
    currData.transactions = _mempool->getAllTransactions();

    return currData; 
}

bool Node::createWallet(std::string username, std::string password, std::string& outPubkey, std::string& outEncPriv, std::string& outSalt, std::string& outIv) 
{
    std::lock_guard<std::mutex> walletmanagermutex(_walletmanagerMutex);
    return this->_walletmanager->createAndSave(username, password, outPubkey, outEncPriv, outSalt, outIv);
}

bool Node::saveExternalWallet(const std::string& name, const std::string& pubkey, const std::string& enc_priv, const std::string& salt, const std::string& iv)
{
    std::lock_guard<std::mutex> walletmanagermutex(_walletmanagerMutex);
    return this->_walletmanager->saveExternalWallet(name, pubkey, enc_priv, salt, iv);
}

bool Node::loginIntoWallet(std::string username, std::string password,Wallet& wallet)
{
    std::lock_guard<std::mutex> walletmanagermutex(_walletmanagerMutex);
    return this->_walletmanager->loadWalletByName(username, password, wallet);
}
double Node::getUserBalance(std::string address) {
    std::lock_guard<std::mutex> chainstatemutex(_chainstateMutex);
    return this->_chainstate->calculateBalance(address);
}

std::vector<Block> Node::getBlockRange(uint32_t fromHeight, uint32_t maxCount)
{
    std::lock_guard<std::mutex> lock(_blockchainMutex);
    std::vector<Block> result;
    uint32_t chainHeight = _blockchain->getHeight();

    for (uint32_t h = fromHeight;
        h <= chainHeight && result.size() < maxCount;
        h++)
    {
        result.push_back(_blockchain->getBlockAtHeight(h));
    }
    return result;
}

std::vector<Transaction> Node::getMempoolTransactions()
{
    std::lock_guard<std::mutex> lock(_mempoolMutex);
    return _mempool->getAllTransactions();
}