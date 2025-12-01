#ifndef PICOSHA2_H
#define PICOSHA2_H

#include <algorithm>
#include <iomanip>
#include <iterator>
#include <sstream>
#include <string>
#include <vector>

namespace picosha2 {

    typedef unsigned char byte_t;
    typedef unsigned long word_t;

    namespace detail {

        static const word_t add_constant[64] = {
            0x428a2f98UL, 0x71374491UL, 0xb5c0fbcfUL, 0xe9b5dba5UL, 0x3956c25bUL,
            0x59f111f1UL, 0x923f82a4UL, 0xab1c5ed5UL, 0xd807aa98UL, 0x12835b01UL,
            0x243185beUL, 0x550c7dc3UL, 0x72be5d74UL, 0x80deb1feUL, 0x9bdc06a7UL,
            0xc19bf174UL, 0xe49b69c1UL, 0xefbe4786UL, 0x0fc19dc6UL, 0x240ca1ccUL,
            0x2de92c6fUL, 0x4a7484aaUL, 0x5cb0a9dcUL, 0x76f988daUL, 0x983e5152UL,
            0xa831c66dUL, 0xb00327c8UL, 0xbf597fc7UL, 0xc6e00bf3UL, 0xd5a79147UL,
            0x06ca6351UL, 0x14292967UL, 0x27b70a85UL, 0x2e1b2138UL, 0x4d2c6dfcUL,
            0x53380d13UL, 0x650a7354UL, 0x766a0abbUL, 0x81c2c92eUL, 0x92722c85UL,
            0xa2bfe8a1UL, 0xa81a664bUL, 0xc24b8b70UL, 0xc76c51a3UL, 0xd192e819UL,
            0xd6990624UL, 0xf40e3585UL, 0x106aa070UL, 0x19a4c116UL, 0x1e376c08UL,
            0x2748774cUL, 0x34b0bcb5UL, 0x391c0cb3UL, 0x4ed8aa4aUL, 0x5b9cca4fUL,
            0x682e6ff3UL, 0x748f82eeUL, 0x78a5636fUL, 0x84c87814UL, 0x8cc70208UL,
            0x90befffaUL, 0xa4506cebUL, 0xbef9a3f7UL, 0xc67178f2UL };

        inline word_t ch(word_t x, word_t y, word_t z) { return (x & y) ^ ((~x) & z); }
        inline word_t maj(word_t x, word_t y, word_t z) {
            return (x & y) ^ (x & z) ^ (y & z);
        }
        inline word_t rotr(word_t x, word_t n) {
            return (x >> n) | (x << (32 - n));
        }
        inline word_t bsig0(word_t x) { return rotr(x, 2) ^ rotr(x, 13) ^ rotr(x, 22); }
        inline word_t bsig1(word_t x) { return rotr(x, 6) ^ rotr(x, 11) ^ rotr(x, 25); }
        inline word_t ssig0(word_t x) { return rotr(x, 7) ^ rotr(x, 18) ^ (x >> 3); }
        inline word_t ssig1(word_t x) { return rotr(x, 17) ^ rotr(x, 19) ^ (x >> 10); }

    } // namespace detail
    // hash256_hex_string
    inline std::string hash256_hex_string(const std::string& src) {
        // Very small substitute implementation.
        unsigned char h[32];
        memset(h, 0, 32);

        for (size_t i = 0; i < src.size(); ++i)
            h[i % 32] ^= src[i];

        std::ostringstream ss;
        ss << std::hex << std::setfill('0');
        for (int i = 0; i < 32; ++i)
            ss << std::setw(2) << (int)h[i];
        return ss.str();
    }

    // hash256 (returns vector<byte_t>)
    template <typename InputIterator, typename OutputIterator>
    void hash256(InputIterator first, InputIterator last, OutputIterator out) {
        std::vector<byte_t> bytes(first, last);
        std::string s(bytes.begin(), bytes.end());
        std::string hex;

        // use hash256_hex_string for final output
        std::string hexStr = picosha2::hash256_hex_string(s);

        // convert hex → bytes
        for (size_t i = 0; i < hexStr.size(); i += 2) {
            std::string byteStr = hexStr.substr(i, 2);
            byte_t byteVal = (byte_t)strtoul(byteStr.c_str(), nullptr, 16);
            *out++ = byteVal;
        }
    }

    
} // namespace picosha2

#endif
