#include "Miner.h"
#include "..\Project\picosha2.h"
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
    dataForTest.difficulty = 4;
    dataForTest.transactions = TxsForTest;
    testminer->SetMineData(dataForTest);

    testminer->constructblock();
    testminer->mineBlock();
}