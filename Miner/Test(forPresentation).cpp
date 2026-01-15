#include "Miner.hpp"
#include "picosha2.h"
#include <chrono>
#include <iostream>

int main(void) 
{
	Miner* testminer = new Miner("AddressExample");
    Transaction tx(
        "SenderAddress",
        "RecieverAdresss",
        32.0,
        time(nullptr),
        ""
    );
    tx.setSignature("signature");
    tx.computeId();
    std::cout << "Created New Transaction, New Transaction's Hash: " << tx.getId() << "\n";
    Transaction tx1(
        "SenderAddress",
        "RecieverAdresss",
        32.0,
        time(nullptr),
        ""
    );
    tx1.setSignature("signature");
    tx1.computeId();
    std::cout << "Created New Transaction, New Transaction's Hash: " << tx1.getId() << "\n";
    Transaction tx2(
        "SenderAddress",
        "RecieverAdresss",
        12.0,
        time(nullptr),
        ""
    );
    tx2.setSignature("signature");
    tx2.computeId();
    std::cout << "Created New Transaction, New Transaction's Hash: " << tx2.getId() << "\n";
    std::vector<Transaction> TxsForTest;
    TxsForTest.push_back(tx);
    TxsForTest.push_back(tx1);
    TxsForTest.push_back(tx2);

    MineData dataForTest;
    dataForTest.previousBlockHash = "PrevBlockHash";
    dataForTest.blockHeight = 12;
    dataForTest.difficulty = 2;
    dataForTest.transactions = TxsForTest;
    testminer->SetMineData(dataForTest);

    testminer->constructblock();

    for (int nonce = 0; nonce < 5; nonce++) {
        std::string data = "test" + std::to_string(nonce);
        std::string hash = picosha2::hash256_hex_string(data);

        std::cout << "Data: " << data << std::endl;
        std::cout << "Hash: " << hash << std::endl;
        std::cout << std::endl;
    }

    //testminer->mineBlock();
}