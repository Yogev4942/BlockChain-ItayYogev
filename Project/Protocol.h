#pragma once

#include <cstdint>
#include <vector>
#include <string>
#include "Wallet.h"
#include "Transaction.h"
#include "Block.h"
#include "Blockchain.h"
#include "Storage.h"
#include "Chainstate.h"


enum class MessageType : uint8_t
{
    // --- P2P: NODE TO NODE (Sync & Handshake) ---
    NODE_TO_NODE_HELLO = 0,         // Initial handshake
    NODE_TO_NODE_HELLO_ACK = 1,     // Handshake confirmation
    NODE_TO_NODE_GET_HEIGHT = 2,    // Asking neighbor for chain length
    NODE_TO_NODE_HEIGHT_DATA = 3,   // Neighbor sending its chain length
    NODE_TO_NODE_GET_BLOCK = 4,      // Requesting a specific block
    NODE_TO_NODE_BLOCK_DATA = 5,     // Sending the actual block data

    // --- MINING: MINER <-> NODE ---
    MINER_TO_NODE_GET_WORK = 10,     // Miner asking for transactions to mine
    NODE_TO_MINER_WORK_DATA = 11,    // Node sending transactions + last hash
    MINER_TO_NODE_SUBMIT_BLOCK = 12, // Miner found a solution (Nonce)
    NODE_TO_MINER_RESULT_ACK = 13,   // Node confirming if block is valid
    NODE_TO_MINER_NEW_TIP_PUSH = 14, // Node telling miner: "Stop! New block found by others"

    // --- WALLET: USER <-> NODE ---
    USER_TO_NODE_SEND_TX = 20,       // User sending a new transaction
    NODE_TO_USER_TX_STATUS = 21,     // Node confirming transaction in Mempool
    USER_TO_NODE_GET_BALANCE = 22,   // User asking for their coins
    NODE_TO_USER_BALANCE_DATA = 23,  // Node returning the balance

    // --- ERROR HANDLING ---
    SYSTEM_ERROR = 99                // General error message
};


struct MessageHeader
{
    MessageType type;
    uint32_t payloadSize;
};

struct Message
{
    MessageHeader header;
    std::vector<uint8_t> payload;
};

class Protocol
{
public:
    // Serialize Message
    static std::vector<uint8_t> serialize(const Message& msg);

    // Deserialize to Message
    static bool deserialize(const std::vector<uint8_t>& buffer, Message& outMsg);

    static Message createMessage(MessageType type, const std::vector<uint8_t>& payload = {});



    //selirazeToBytes
    static std::vector<uint8_t> serializeString(const Transaction& tx);


    //WALLET - NODE FUNCS
    static std::vector<uint8_t> serializeTransactionPayload(const Transaction& tx);
};
