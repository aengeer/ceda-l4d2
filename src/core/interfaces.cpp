#include "../context.hpp"
#include "interfaces.hpp"
#include <libloaderapi.h>
#include <minwindef.h>
#include <cstddef>

void interfaces::setup() {
    client = Capture<IBaseClientDLL>("client.dll", "VClient018");

    /*.text:100A8A10                                                 CHLClient__HudProcessInput proc near    ; DATA XREF: .rdata:10564440↓o
        .text:100A8A10 55                                                              push    ebp
        .text:100A8A11 8B EC                                                           mov     ebp, esp
        .text:100A8A13 E8 F8 F7 17 00                                                  call    GetClientMode
        .text:100A8A18 8B 10                                                           mov     edx, [eax]
        .text:100A8A1A 8B C8                                                           mov     ecx, eax
        .text:100A8A1C 8B 52 34                                                        mov     edx, [edx+34h]
        .text:100A8A1F 5D                                                              pop     ebp
        .text:100A8A20 FF E2                                                           jmp     edx
        .text:100A8A20                                                 CHLClient__HudProcessInput endp*/

    // GetClientMode is dword so pointer is F8 F7 17 00 so 4 bytes before that pointer is those bytes that I should skip to access GetClientMode :kafif:

    clientMode = **reinterpret_cast<IClientModeShared***>((*reinterpret_cast<unsigned int**>(client))[9] + 4);

    engine = Capture<IVEngineClient>("client.dll", "VEngineClient013");
    entityList = Capture<IClientEntityList>("client.dll", "VClientEntityList003");

    engineTrace = Capture<IEngineTrace>("engine.dll", "EngineTraceClient003");
}

template <typename Interface>

Interface* interfaces::Capture(const char* moduleName, const char* interfaceName) {
    HMODULE hHandle = GetModuleHandleA(moduleName);

    if (!hHandle) {
        return nullptr;
    }

    FARPROC functionAddress = GetProcAddress(hHandle, interfaceName);

    if (!functionAddress) {
        return nullptr;
    }

    using Function = Interface* (*)(const char*, int*);

    Function CreateInterface = reinterpret_cast<Function>(functionAddress);

    return CreateInterface(interfaceName, nullptr);
}