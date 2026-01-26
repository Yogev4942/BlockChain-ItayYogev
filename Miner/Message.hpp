#pragma once
#include <string>
#include "json.hpp"


struct Message {
	std::string request_id;
	nlohmann::json payload;

	NLOHMANN_DEFINE_TYPE_INTRUSIVE(
		Message,
		request_id,
		payload
	)
};