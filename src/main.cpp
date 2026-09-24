#include <exception>
#include <iostream>

#include "context.hpp"
#include "core/hooks.hpp"

DWORD WINAPI cheat_thread(LPVOID lpReserved) {
  AllocConsole();
  freopen_s((FILE**)stdout, "CONOUT$", "w", stdout);
  printf("CHEAT LOADED\n");
  try {
    while (!GetAsyncKeyState(VK_DELETE)) {
      Sleep(100);
    }

  } catch (std::exception& ex) {
    std::cerr << ex.what();
  };
  printf("UNLOAD\n");
  FreeConsole();
  FreeLibraryAndExitThread((HMODULE)lpReserved, 0);
  return 0;
};

BOOL WINAPI dll_main(HINSTANCE hinstDLL,  // handle to DLL module
                     DWORD fdwReason,     // reason for calling function
                     LPVOID lpReserved)   // reserved
{
  // Perform actions based on the reason for calling.
  switch (fdwReason) {
    case DLL_PROCESS_ATTACH:
      // Initialize once for each new process.
      // Return FALSE to fail DLL load.
      DisableThreadLibraryCalls(hinstDLL);
      if (auto hHandle = CreateThread(nullptr, 0, cheat_thread, hinstDLL, 0, nullptr)) {
        CloseHandle(hHandle);
      }
      break;

    case DLL_THREAD_ATTACH:
      // Do thread-specific initialization.
      break;

    case DLL_THREAD_DETACH:
      // Do thread-specific cleanup.
      break;

    case DLL_PROCESS_DETACH:
      // Perform any necessary cleanup.
      break;
  }
  return TRUE;  // Successful DLL_PROCESS_ATTACH.
}