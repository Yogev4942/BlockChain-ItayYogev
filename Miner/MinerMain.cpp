// MinerMain.cpp
#include "..\Project\NetworkSession.h"
#include "Miner.hpp"
#include <iostream>

int main() {
    asio::io_context io;
    tcp::socket socket(io);
    Miner minerLogic("MINER_01"); // Initialize Miner with an address

    // Connect to the Full Node
    asio::ip::tcp::endpoint nodeEndpoint(asio::ip::make_address("127.0.0.1"), 8080);
    socket.connect(nodeEndpoint);

    // Define how to handle messages from the Node
    auto onReceive = [&](std::shared_ptr<NetworkSession> session, const Message& msg) {
        if (msg.header.type == MessageType::NODE_TO_MINER_WORK_DATA) {
            std::cout << "[Miner] New block data received. Mining..." << std::endl;
            minerLogic.constructblock();
            minerLogic.mineBlock();
            // TODO: session->send(SubmitBlockMessage)
        }
        };

    auto session = std::make_shared<NetworkSession>(std::move(socket), onReceive);
    session->start();

    // Initial Request: Ask Node for work
    session->send(Protocol::createMessage(MessageType::MINER_TO_NODE_GET_WORK, {}));

    io.run(); // Keeps the miner listening
    return 0;
}