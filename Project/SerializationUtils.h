#pragma once
#include <vector>
#include <string>

class SerializationUtils 
{
public:
	static void appendBytes(std::vector<uint8_t>& buf, const void* data, size_t size);
	static void appendString(std::vector<uint8_t>& buf, const std::string& s);
};