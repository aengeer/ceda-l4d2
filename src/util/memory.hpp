#pragma once
#include "../context.hpp"

namespace mem {
    void setup();

    template <typename T, typename... Args>

    inline T callVFunc(void* thisPtr, size_t index, Args... args) {
        void** vtable = *reinterpret_cast<void***>(thisPtr);

        using Function = T(__thiscall*)(void*, decltype(args)...);
        Function function = reinterpret_cast<Function>(vtable[index]);

        return function(thisPtr, args...);
    }

    constexpr void* get(void* thisPtr, size_t index) {
        return (*static_cast<void***>(thisPtr))[index];
    }

    inline uintptr_t relativeToAbsolute(uintptr_t relAddr) {
        return static_cast<uintptr_t>(relAddr + 4 + *reinterpret_cast<int*>(relAddr));
    }

    uint8_t* patternScan(const char* moduleName, const char* pattern);
    // return addresses
    inline uint8_t* allocKeyValuesEngine = nullptr;
    inline uint8_t* allocKeyValuesClient = nullptr;
    inline uint8_t* insertIntoTree = nullptr;

    // functions
    inline uint8_t* keyValuesFromString = nullptr;

    // interfaces
    inline uint8_t* glowManager = nullptr;

}  // namespace mem
