#pragma once
#include "json.hpp"

template <typename T>
std::string serialize(const T& obj) {
    nlohmann::json j = obj; 
    return j.dump();        
}