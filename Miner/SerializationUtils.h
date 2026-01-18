#pragma once
#include <vector>
#include <string>
#include <cstdint>

class SerializationUtils {
public:
    SerializationUtils() = default;

    static void appendString(std::vector<uint8_t>& out, const std::string& s);
    static void appendBytes(std::vector<uint8_t>& out, const void* data, size_t len);
    static std::string readString(const std::vector<uint8_t>& buf, size_t& offset);
private:
};
