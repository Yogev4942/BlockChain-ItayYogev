#pragma once
#include <vector>
#include <string>
#include <cstdint>

class SerializationUtils {
public:
    void appendString(std::vector<uint8_t>& out, const std::string& s);
    void appendBytes(std::vector<uint8_t>& out, const void* data, size_t len);
};
