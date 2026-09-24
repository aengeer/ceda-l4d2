#pragma once
#include "../context.hpp"

namespace memoryhandle {
    void Setup();

    template <typename T, typename... Args>

    inline T CallVFunc(void *thisPtr, size_t index, Args... args) {
        void **vtable = *reinterpret_cast<void ***>(thisPtr);

        using Fn = T (*)(void *, Args...);
        Fn targetFunc = reinterpret_cast<Fn>(vtable[index]);

        return targetFunc(thisPtr, args...);
    }

    constexpr void *Get(void *thisPtr, size_t index) {
        return (*static_cast<void ***>(thisPtr))[index];
    }

    inline uintptr_t RelativeToAbsolute(uintptr_t relAddr) {
        return static_cast<uintptr_t>(relAddr + 4 + *reinterpret_cast<int *>(relAddr));
    }

    uint8_t *PatternScan(const char *moduleName, const char *pattern);
    // return addresses
    // uint8_t* allocKeyValuesEngine = nullptr;
    // uint8_t* allocKeyValuesClient = nullptr;
    // uint8_t* insertIntoTree = nullptr;

    // functions
    // uint8_t* keyValuesFromString = nullptr;

    // interfaces
    // uint8_t* glowManager = nullptr;

} // namespace memoryhandle
