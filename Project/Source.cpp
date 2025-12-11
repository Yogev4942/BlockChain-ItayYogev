#include <iostream>
#include <ctime>
#include "Wallet.h"
#include "Transaction.h"
#include "Block.h"
#include "Blockchain.h"
#include "Storage.h"

int main()
{
    std::cout << "===== DEMO: Wallet + Transaction + Block + Blockchain =====\n\n";

    // -----------------------------
    // 1. Create two wallets
    // -----------------------------
    Wallet alice;
    Wallet bob;

    std::cout << "[1] Generating keys...\n";
    alice.createNewKeys();
    bob.createNewKeys();

    std::cout << "Alice Public Key: " << alice.getPublicKey() << "\n";
    std::cout << "Bob   Public Key: " << bob.getPublicKey() << "\n\n";

    // -----------------------------
    // 2. Save wallets to storage
    // -----------------------------
    //std::cout << "[2] Saving wallets to storage...\n";

    alice.saveToStorage("wallets.db", "alice_wallet", "1234");
    bob.saveToStorage("wallets.db", "bob_wallet", "1234");

    // -----------------------------
    // 3. Load wallets again to verify
    // -----------------------------
    Wallet aliceLoaded, bobLoaded;
   // std::cout << "[3] Loading wallets from storage...\n";

    aliceLoaded.loadFromStorage("wallets.db", "alice_wallet", "1234");
    bobLoaded.loadFromStorage("wallets.db", "bob_wallet", "1234");

//    std::cout << "Loaded Alice Public Key: " << aliceLoaded.getPublicKey() << "\n";
  //  std::cout << "Loaded Bob   Public Key: " << bobLoaded.getPublicKey() << "\n\n";


    // -----------------------------
    // 4. Create a transaction
    // -----------------------------
    std::cout << "[4] Creating a transaction...\n";

    Transaction tx(
        aliceLoaded.getPublicKey(),
        bobLoaded.getPublicKey(),
        50.0,
        time(nullptr),
        ""
    );

    // Sign the transaction data (serialized inside)
    std::vector<uint8_t> ser = tx.serialize();
    std::string dataToSign(ser.begin(), ser.end());

    std::string signature = aliceLoaded.signMessage(dataToSign);
    tx.setSignature(signature);
    tx.computeId();

    std::cout << "Transaction ID: " << tx.getId() << "\n\n";


    // -----------------------------
    // 5. Create blockchain + new block
    // -----------------------------
    std::cout << "[5] Creating blockchain + block...\n";

    Blockchain chain;

    Block newBlock(chain.getLatestBlock().getHash(),"", time(nullptr),{},0,3);
    newBlock.addTransaction(tx);
    newBlock.finalize();

    chain.addBlock(newBlock);

    std::cout << "New Block Hash:   " << newBlock.getHash() << "\n";
    std::cout << "Previous Block:   " << newBlock.getPrevHash() << "\n";
    std::cout << "Blockchain valid: "
        << (chain.validateChain() ? "YES" : "NO") << "\n";

    std::cout << "\n" <<  "-----------------------------\n" << "Testing storage: \n";

    //TESTING STORAGE => Initializing a new blockchain.db
    Storage storage("Blockchain.db");
    storage.init();

    //saving both Transaction and Block
    std::cout << " [1] Saving Transaction to storage, Status: " << storage.saveTransaction(tx) << "\n"; 
    std::cout << " [2] Saving block to storage, Status: " << storage.saveBlock(newBlock) << "\n";

    Block loadedfromdb;
    Transaction transactionfromdb;
    std::cout << " [3] Loading Block from data base Status: " << storage.loadBlock(newBlock.getHash(), loadedfromdb) << "\n";
    std::cout << " [4] Loading Transaction from data base Status: " << storage.loadTransaction(tx.getHash(), transactionfromdb) << "\n";
    std::cout << "Loaded hash: " << loadedfromdb.getHash() << "\nLoaded reciever key: " << transactionfromdb.getReciever() << "\nLoaded sender key: " << transactionfromdb.getSender() << "\n";

    return 0;
}
