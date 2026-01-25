#pragma once
#include "Message.hpp"

enum class ResponseType {
	HELLO,
	GET_MINEDATA,
	SUBMIT_BLOCK
};

struct Response : public Message {
	ResponseType type;
	std::string status; 
	std::string error; 

	NLOHMANN_DEFINE_TYPE_INTRUSIVE(Response, type, request_id, status, payload, error)
};