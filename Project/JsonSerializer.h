#pragma once
#include "json.h"

template <typename T>
std::string serialize(const T& obj) {
    nlohmann::json j = obj;
    return j.dump();
}