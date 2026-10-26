#pragma once

#include "../hooks.hpp"
#include "../../util/memory.hpp"

void* __stdcall hooks::allocKeysValuesMemory(const int size) {
    if (const int bypass = reinterpret_cast<int>(_ReturnAddress());
        bypass == reinterpret_cast<int>(mem::allocKeyValuesClient) ||
        bypass == reinterpret_cast<int>(mem::allocKeyValuesEngine))

        return nullptr;

    return allocKeysValuesMemoryOriginal(interfaces::keyValuesSystem, size);
}