#pragma once
#include <string>
#include "json.h"
#include "MessageType.h"

class Message {
protected:
	std::string id;
	MessageType type;
	nlohmann::json payload;
	static std::string generateId() {
		static std::atomic<int> counter{ 0 };
		return "msg_" + std::to_string(++counter);
	}
public:
	Message() = default;
	Message(MessageType t) : type(t), id(generateId()) {}

	std::string getId() const { return this->id; }
	virtual nlohmann::json toJson() const = 0;
	virtual void fromJson(const nlohmann::json& j) = 0;
};