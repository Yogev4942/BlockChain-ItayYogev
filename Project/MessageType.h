#pragma once
#include "json.h"

enum class MessageType {
    // Requests
    HELLO_REQUEST,
    MINEDATA_REQUEST,
    SUBMIT_BLOCK_REQUEST,
    GetBalanceRequest,

    // Responses
    HELLO_RESPONSE,
    MINEDATA_RESPONSE,
    SUBMIT_BLOCK_RESPONSE,
    GetBalanceResponse,
};

NLOHMANN_JSON_SERIALIZE_ENUM(MessageType, {
    {MessageType::HELLO_REQUEST, "HELLO_REQUEST"},
    {MessageType::MINEDATA_REQUEST, "GET_WORK_REQUEST"},
    {MessageType::SUBMIT_BLOCK_REQUEST, "SUBMIT_BLOCK_REQUEST"},
    {MessageType::GetBalanceRequest, "GetBalanceRequest"},
    {MessageType::HELLO_RESPONSE, "HELLO_RESPONSE"},
    {MessageType::MINEDATA_RESPONSE, "WORK_DATA_RESPONSE"},
    {MessageType::SUBMIT_BLOCK_RESPONSE, "BLOCK_RESULT_RESPONSE"},
    {MessageType::GetBalanceResponse, "GetBalanceResponse"},
    })