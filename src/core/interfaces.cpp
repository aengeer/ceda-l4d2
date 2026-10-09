#include "../context.hpp"
#include "interfaces.hpp"
#include <libloaderapi.h>

template <typename Interface>

Interface* interfaces::Capture(const char* moduleName, const char* interfaceName) {
    HANDLE hHandle = GetModuleHandle(interfaceName);

    if (!hHandle) {
        return nullptr;
    }
}