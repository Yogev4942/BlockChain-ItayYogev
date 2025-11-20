#include "SerializationUtils.h"

void SerializationUtils::appendBytes(std::vector<uint8_t>& buf, const void* data, size_t size)
{
    const uint8_t* p = reinterpret_cast<const uint8_t*>(data);
    buf.insert(buf.end(), p, p + size);
}

void SerializationUtils::appendString(std::vector<uint8_t>& buf, const std::string& s)
{
    uint32_t len = s.size();
    appendBytes(buf, &len, sizeof(len));
    appendBytes(buf, s.data(), len);
}
