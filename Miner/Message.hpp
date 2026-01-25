#pragma once
#include "MessageType.hpp"
#include <string>
#include "json.hpp"

struct MessageEnvelope {
	MessageType type; 
	std::string request_id; 
	nlohmann::json payload;
	std::string status; 
	std::string error;


	NLOHMANN_DEFINE_TYPE_INTRUSIVE(
		MessageEnvelope,
		type,
		request_id,
		payload,
		status,
		error
	)
};