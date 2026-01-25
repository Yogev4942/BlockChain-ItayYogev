#pragma once
#include "json.hpp"'

enum MessageType {
	HELLO, 
	GET_MINEDATA,
	SUBMIT_BLOCK
};

NLOHMANN_JSON_SERIALIZE_ENUM(MessageType, {
{HELLO, "HELLO"},
{GET_MINEDATA, "GET_MINEDATA"},
{SUBMIT_BLOCK, "SUBMIT_BLOCK"}})