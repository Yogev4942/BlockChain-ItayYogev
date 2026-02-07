#pragma once
#include <string>
#include "json.hpp"
#include "MessageType.h"

struct Message{
	std::string id;
	MessageType type;
	nlohmann::json payload;

	Message() = default;
	Message(MessageType t) : type(t), id(generateId()) {}

	virtual nlohmann::json toJson() const = 0;
	virtual void fromJson(const nlohmann::json& j) = 0;
private:
	static std::string generateId() {
		static std::atomic<int> counter{ 0 };
		return "msg_" + std::to_string(++counter);
	}
};