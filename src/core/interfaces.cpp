#include "../context.hpp"

#include "../util/mem.hpp"
#include "../ui/ui.hpp"

#include "interfaces.hpp"

void interfaces::setup() {
    client = Capture<IBaseClientDLL>("client.dll", "VClient016");

    /*.text:100A8A10                                                 CHLClient__HudProcessInput proc
       near    ; DATA XREF: .rdata:10564440↓o .text:100A8A10 55 push    ebp .text:100A8A11 8B EC mov
       ebp, esp .text:100A8A13 E8 F8 F7 17 00                                                  call
       GetClientMode .text:100A8A18 8B 10 mov     edx, [eax] .text:100A8A1A 8B C8 mov     ecx, eax
        .text:100A8A1C 8B 52 34                                                        mov     edx,
       [edx+34h] .text:100A8A1F 5D                                                              pop
       ebp .text:100A8A20 FF E2                                                           jmp edx
        .text:100A8A20                                                 CHLClient__HudProcessInput
       endp*/
    // this comm broke because of clangd)
    // GetClientMode is dword so pointer is F8 F7 17 00 so 4 bytes before that pointer is those
    // bytes that I should skip to access GetClientMode :kafif:

    uintptr_t relOffsetAddr = (*reinterpret_cast<uintptr_t**>(client))[9] + 4;
    uintptr_t getClientModeAddr = mem::relativeToAbsolute(relOffsetAddr);
    using GetClientModeFn = IClientModeShared*(__cdecl*)();
    clientMode = reinterpret_cast<GetClientModeFn>(getClientModeAddr)();

    engine = Capture<IVEngineClient>("engine.dll", "VEngineClient013");
    entityList = Capture<IClientEntityList>("client.dll", "VClientEntityList003");
    engineTrace = Capture<IEngineTrace>("engine.dll", "EngineTraceClient003");

    /*
    .text:10115B20                         ; int CVRenderView::SceneEnd__()
    .text:10115B20                         CVRenderView__SceneEnd__ proc near      ; DATA XREF: .rdata:10377900↓o
    .text:10115B20 8B 0D C0 7B 42 10                       mov     ecx, off_10427BC0
    .text:10115B26 8B 01                                   mov     eax, [ecx]
    .text:10115B28 8B 50 14                                mov     edx, [eax+14h]
    .text:10115B2B FF E2                                   jmp     edx
    .text:10115B2B                         CVRenderView__SceneEnd__ endp
    */

    engineView = Capture<IVEngineView>("engine.dll", "VEngineRenderView013");

    uint8_t* pDeviceAddr =
        mem::patternScan("shaderapidx9.dll", "A1 ? ? ? ? 8B 08 8B 91 A8 00 00 00 50 FF D2");
    if (pDeviceAddr) {
        pDevice = **reinterpret_cast<IDirect3DDevice9***>(pDeviceAddr + 1);
    }

    surface = Capture<ISurface>("vguimatsurface.dll", "VGUI_Surface031");
}

template <typename Interface>

Interface* interfaces::Capture(const char* moduleName, const char* interfaceName) {
    const HINSTANCE hHandle = GetModuleHandleA(moduleName);

    if (!hHandle) {
        return nullptr;
    }

    using CreateInterfaceFn = Interface*(__cdecl*)(const char*, int*);
    const CreateInterfaceFn createInterface =
        reinterpret_cast<CreateInterfaceFn>(GetProcAddress(hHandle, "CreateInterface"));

    return createInterface(interfaceName, nullptr);
}