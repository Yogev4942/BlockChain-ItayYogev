#pragma once
#include "Message.hpp"
#include "MessageType.hpp"

struct Response : public Message {
	MessageType type;
	std::string status; 
	std::string error; 

	NLOHMANN_DEFINE_TYPE_INTRUSIVE(Response, type, request_id, status, payload, error)
};