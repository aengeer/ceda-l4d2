#include "RmlUi/Core/Core.h"

#include "context.hpp"

#include "ui/ui.hpp"
#include "util/debug.hpp"
#include "util/mem.hpp"

#include "log/log.hpp"

#include "core/hooks.hpp"
#include "core/interfaces.hpp"

#define WIN32_LEAN_AND_MEAN

DWORD WINAPI Setup(LPVOID lpReserved) {
    logs::setup();

#ifdef DEBUG
    debug::setup();
#endif

    mem::setup();
    interfaces::setup();
    netvars::setup();
    hooks::setup();
    // ui::setup();

    while (!GetAsyncKeyState(VK_DELETE))
        Sleep(200);
    hooks::unhook();
    Rml::Shutdown();

    FreeConsole();
    FreeLibraryAndExitThread((HMODULE)lpReserved, 0);
    return 0;
};

BOOL WINAPI DllMain(HINSTANCE hinstDLL,  // handle to DLL module
                    DWORD fdwReason,     // reason for calling function
                    LPVOID lpReserved)   // reserved
{
    // Perform actions based on the reason for calling.
    switch (fdwReason) {
        case DLL_PROCESS_ATTACH:
            // Initialize once for each new process.
            // Return FALSE to fail DLL load.
            DisableThreadLibraryCalls(hinstDLL);
            if (auto hHandle = CreateThread(nullptr, 0, Setup, hinstDLL, 0, nullptr)) {
                CloseHandle(hHandle);
            }
            break;
    }
    return TRUE;  // Successful DLL_PROCESS_ATTACH.
}