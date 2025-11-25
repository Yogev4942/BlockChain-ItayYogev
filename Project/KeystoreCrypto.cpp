// KeystoreCrypto.cpp
// Compatibility wrappers for picosha2 usage in the project.
// Ensure you have picosha2.h in include path.

#include "picosha2.h"
#include <string>
#include <vector>
#include <cstdint>
#include <sstream>
#include <iomanip>

// Simple wrapper: returns hex string of SHA-256 of input
std::string hashHex(const std::string& input) {
    return picosha2::hash256_hex_string(input);
}

// Wrapper: returns 32-byte hash as vector<uint8_t>
std::vector<uint8_t> hashBytes(const std::string& input) {
    std::vector<uint8_t> out;
    out.reserve(32);
    // picosha2::hash256(InputIt first, InputIt last, OutputIt out)
    picosha2::hash256(input.begin(), input.end(), std::back_inserter(out));
    return out;
}

// Wrapper: fill provided 32-byte buffer with hash bytes
void hashToBuf(const std::string& input, uint8_t* buf32) {
    std::vector<uint8_t> bytes = hashBytes(input);
    if (bytes.size() >= 32) {
        for (int i = 0; i < 32; i++) buf32[i] = bytes[i];
    }
    else {
        // zero-fill if unexpected
        for (int i = 0; i < 32; i++) buf32[i] = 0;
        for (size_t i = 0; i < bytes.size() && i < 32; i++) buf32[i] = bytes[i];
    }
}

/* --- Example uses that might exist in your KeystoreCrypto.cpp ---
   Change your old calls like:
     auto h = picosha2::hash256(someString);   // old (wrong)
   to one of:
     auto hex = hashHex(someString);           // for hex string
     auto bytes = hashBytes(someString);       // for bytes vector
     uint8_t buf[32]; hashToBuf(someString, buf);// for raw 32 bytes
*/

/* If you want I can also:
   - Patch your KeystoreCrypto.cpp automatically (replace all occurrences),
   - Or return a diff showing each replacement line-by-line.
*/
