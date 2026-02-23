#pragma once
#include "json.h"

enum class MessageType {
    // Requests
    HELLO_REQUEST,
    MINEDATA_REQUEST,
    SUBMIT_BLOCK_REQUEST,
    //client's
    Get_Balance_Request,
    Submit_Transaction_Request,
    Login_Request,
    Register_Request,

    // Responses
    HELLO_RESPONSE,
    MINEDATA_RESPONSE,
    SUBMIT_BLOCK_RESPONSE,
    //client's
    Get_Balance_Response,
    Submit_Transaction_Response,
    Login_Response,
    Register_Response,

};

NLOHMANN_JSON_SERIALIZE_ENUM(MessageType, {
    {MessageType::HELLO_REQUEST, "HELLO_REQUEST"},
    {MessageType::MINEDATA_REQUEST, "GET_WORK_REQUEST"},
    {MessageType::SUBMIT_BLOCK_REQUEST, "SUBMIT_BLOCK_REQUEST"},
    {MessageType::Get_Balance_Request, "Get_Balance_Request"},
    {MessageType::Submit_Transaction_Request, "Submit_Transaction_Request"},
    {MessageType::Login_Request, "Login_Request"},
    {MessageType::Register_Request, "Register_Request"},
    {MessageType::HELLO_RESPONSE, "HELLO_RESPONSE"},
    {MessageType::MINEDATA_RESPONSE, "WORK_DATA_RESPONSE"},
    {MessageType::SUBMIT_BLOCK_RESPONSE, "BLOCK_RESULT_RESPONSE"},
    {MessageType::Get_Balance_Response, "Get_Balance_Response"},
    {MessageType::Submit_Transaction_Response, "Submit_Transaction_Response"},
    {MessageType::Login_Response, "Login_Response"},
    {MessageType::Register_Response, "Register_Response"},
    })