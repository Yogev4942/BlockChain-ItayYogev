#include "SerializationUtils.h"
#include <cstring>

void SerializationUtils::appendString(std::vector<uint8_t>& out, const std::string& s) {
    uint32_t len = (uint32_t)s.size();
    out.insert(out.end(), (uint8_t*)&len, (uint8_t*)&len + sizeof(len));
    out.insert(out.end(), (const uint8_t*)s.data(), (const uint8_t*)s.data() + s.size());
}
void SerializationUtils::appendBytes(std::vector<uint8_t>& out, const void* data, size_t len) {
    const uint8_t* p = (const uint8_t*)data;
    out.insert(out.end(), p, p + len);
}

std::string SerializationUtils::readString(const std::vector<uint8_t>& buf, size_t& offset)
{
    uint32_t len;
    memcpy(&len, &buf[offset], sizeof(len));
    offset += sizeof(len);

    std::string s((const char*)&buf[offset], len);
    offset += len;

    return s;
}