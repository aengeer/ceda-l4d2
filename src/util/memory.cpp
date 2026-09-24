#include "memory.hpp"

#include "../context.hpp"

void memoryhandle::Setup() {
    // return addresses
    uint8_t *allocKeyValuesEngine = PatternScan("engine.dll", "? ? ? ? ? ? ? ?");
    uint8_t *allocKeyValuesClient = PatternScan("engine.dll", "? ? ? ? ? ? ? ?");
    uint8_t *insertIntoTree = PatternScan("engine.dll", "? ? ? ? ? ? ? ?");

    // functions
    uint8_t *keyValuesFromString = PatternScan("engine.dll", "? ? ? ? ? ? ? ?");

    // interfaces
    uint8_t *glowManager = PatternScan("engine.dll", "? ? ? ? ? ? ? ?");
}
uint8_t *memoryhandle::PatternScan(const char *moduleName, const char *pattern) {
    static auto PatternToByte = [](const char *pattern) -> const std::vector<int> {
        std::vector<int> bytes = {};
        char *start = const_cast<char *>(pattern);
        const char *end = start + strlen(const_cast<char *>(pattern));

        for (char *current = start; current < end; ++current) {
            if (*current == '?') {
                ++current;
                if (*current == '?')
                    ++current;
                bytes.push_back(-1);

            } else {
                bytes.push_back(std::strtoul(current, &current, 16));
            }
        }
        return bytes;
    };

    const HINSTANCE handle = GetModuleHandle(moduleName);

    if (!handle)
        return nullptr;

    const PIMAGE_DOS_HEADER dosHeader = reinterpret_cast<PIMAGE_DOS_HEADER>(handle);
    const PIMAGE_NT_HEADERS ntHeaders =
        reinterpret_cast<PIMAGE_NT_HEADERS>(reinterpret_cast<uint8_t *>(handle) + dosHeader->e_lfanew);

    const uintptr_t size = ntHeaders->OptionalHeader.SizeOfImage;
    const std::vector<int> bytes = PatternToByte(pattern);
    uint8_t *scanBytes = reinterpret_cast<uint8_t *>(handle);

    const size_t _size = bytes.size();
    const int *_data = bytes.data();

    for (size_t iter = 0; iter < size - _size; ++iter) {
        bool found = true;
        for (size_t iter2 = 0; iter2 < _size; ++iter2) {
            if (scanBytes[iter + iter2] != _data[iter2] && _data[iter2] != -1) {
                found = false;
                break;
            }
        }
        if (found) {
            return &scanBytes[iter];
        }
    }

    return nullptr;
}