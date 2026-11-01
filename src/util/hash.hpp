#pragma once

#include "../context.hpp"

namespace hash {
    // fnv-1a 32 bit constants
    constexpr unsigned int BASE = 0x811C9DC5;
    constexpr unsigned int PRIME = 0x01000193;

    // compile-time 32 bit FNV-1a hash
    consteval unsigned int compileTime(const char* data, const unsigned int value = BASE) {
        return (data[0] == '\0') ? value : compileTime(&data[1], (value ^ int(data[0])) * PRIME);
    }

    // run-time 32 bit FNV-1a hash
    inline const unsigned int runTime(const std::string_view data) {
        unsigned int hashed = BASE;

        // hash characters
        for (const char& character : data) {
            hashed ^= character;
            hashed *= PRIME;
        }

        return hashed;
    }
}