#pragma once
#include <string>
#include <vector>
#include "Transaction.hpp"
#include "..\Project\Json.h"
#include "..\Project\Transaction.h"

//A struct of all the data needed for the current mine
struct MineData {
    uint32_t blockHeight;
    std::string previousBlockHash;
    uint32_t difficulty;
    std::vector<Transaction> transactions;

    NLOHMANN_DEFINE_TYPE_INTRUSIVE(MineData,blockHeight,previousBlockHash,difficulty,transactions)
};
