#pragma once

#include <cstdint>
#include "../context.hpp"

namespace hash {
    // fnv-1a 32 bit constants
    constexpr uint32_t BASE = 0x811C9DC5;
    constexpr uint32_t PRIME = 0x01000193;

    // compile-time 32 bit FNV-1a hash
    consteval uint32_t CompileTime(const char* data, const uint32_t value = BASE) {
        return (data[0] == '\0') ? value : CompileTime(&data[1], (value ^ int(data[0])) * PRIME);
    }

    // run-time 32 bit FNV-1a hash
    inline const uint32_t RunTime(const std::string_view data) {
        uint32_t hashed = BASE;

        // hash characters
        for (const char& character : data) {
            hashed ^= character;
            hashed *= PRIME;
        }

        return hashed;
    }
}