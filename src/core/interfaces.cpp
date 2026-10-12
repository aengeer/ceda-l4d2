#include "../context.hpp"
#include "interfaces.hpp"
#include <libloaderapi.h>
#include <cstddef>

template <typename Interface>

Interface* interfaces::Capture(const char* moduleName, const char* interfaceName) {
    HANDLE hHandle = GetModuleHandle(moduleName);

    if (!hHandle) {
        return nullptr;
    }

    FARPROC functionAddress = GetProcAddress(hHandle, "CreateInterface");

    if (!functionAddress) {
        return nullptr;
    }

    using Function = Interface* (*)(const char*, int*);

    Function CreateInterface = reinterpret_cast<Function>(functionAddress);

    return CreateInterface(interfaceName, nullptr);
}