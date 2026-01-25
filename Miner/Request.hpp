#pragma once
#include "Message.hpp"
#include "RequestType.hpp"

struct Request : public Message {
	RequestType type;

	NLOHMANN_DEFINE_TYPE_INTRUSIVE(Request, type, request_id, payload)
};