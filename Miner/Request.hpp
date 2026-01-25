#pragma once
#include "Message.hpp"
#include "MessageType.hpp"

struct Request : public Message {
	MessageType type;

	NLOHMANN_DEFINE_TYPE_INTRUSIVE(Request, type, request_id, payload)
};