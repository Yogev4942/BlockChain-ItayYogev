#pragma once
#include "Message.hpp"

enum class RequestType {
	HELLO,
	GET_MINEDATA,
	SUBMIT_BLOCK
};


struct Request : public Message {
	RequestType type;

	NLOHMANN_DEFINE_TYPE_INTRUSIVE(Request, type, request_id, payload)
};