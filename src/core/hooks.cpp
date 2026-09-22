#include <memory>

#include "../../build/_deps/polyhook_2-src/polyhook2/Virtuals/VFuncSwapHook.hpp"
#include "../context.hpp"
#include "../sdk/sdk.hpp"

// typedef void (*GetScreenSizeFn)(void *, int &, int &);
// GetScreenSizeFn oGetScreenSize = nullptr;

// void hkGetScreenSize(void *thisPtr, int &width, int &height) {
//   oGetScreenSize(thisPtr, width, height);

//   width = 1920;
//   height = 1080;
// }

// std::unique_ptr<PLH::VFuncSwapHook> g_EngineHook = nullptr;
// uint64_t g_EngineTrampoline = 0;

// void InitializeEngineHook() {
//   if (!Interfaces::Engine)
//     return;

//   g_EngineHook = std::make_unique<PLH::VFuncSwapHook>(
//       (uint64_t)Interfaces::Engine, IEngineClient::indices::GETSCREENSIZE,
//       (uint64_t)&hkGetScreenSize, &g_EngineTrampoline);

//   if (g_EngineHook->hook()) {
//     oGetScreenSize = PLH::FnCast(g_EngineTrampoline, oGetScreenSize);
//   }
// }
