#pragma once
#include "json.hpp"

template <typename T>
T deserialize(const std::string& jsonString) {
    try {
        auto j = nlohmann::json::parse(jsonString);

        return j.get<T>();
    }
    catch (const nlohmann::json::exception& e) {
        throw std::runtime_error("JSON Deserialization failed: " + std::string(e.what()));
    }
}