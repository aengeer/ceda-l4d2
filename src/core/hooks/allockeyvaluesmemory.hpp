#pragma once
#include <cstdint>
#include "../hooks.hpp"
#include "../../util/memory.hpp"

void* __thiscall hooks::AllocKeysValuesMemory(const int size) {
    if (const int bypass = reinterpret_cast<int>(_ReturnAddress());
        bypass == reinterpret_cast<int>(mem::allocKeyValuesClient) ||
        bypass == reinterpret_cast<int>(mem::allocKeyValuesEngine))

        return nullptr;
}