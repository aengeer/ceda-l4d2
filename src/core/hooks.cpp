#include "../context.hpp"

#include "polyhook2/Virtuals/VFuncSwapHook.hpp"

#include "interfaces.hpp"
#include "hooks.hpp"

#include "detours/lockcursor.hpp"
#include "detours/createmove.hpp"
#include "detours/endscene.hpp"
#include "detours/wndproc.hpp"

void hooks::setup() {
    hooks::HOOK(hookMap,
                59,
                reinterpret_cast<uint64_t>(&hooks::lockCursor),
                originalMap,
                hooks::lockCursorHk,
                reinterpret_cast<uint64_t>(interfaces::surface),
                hooks::lockCursorOg);

    ui::gameWindow = FindWindowA("Valve001", nullptr);
    if (ui::gameWindow) {
        hooks::wndProcOg = reinterpret_cast<WNDPROC>(
            SetWindowLongPtr(ui::gameWindow, -4, reinterpret_cast<LONG_PTR>(hooks::wndProc)));
    }

    if (interfaces::pDevice) {
        hooks::HOOK(hookMap,
                    42,
                    reinterpret_cast<uint64_t>(&hooks::endScene),
                    originalMap,
                    hooks::endSceneHk,
                    reinterpret_cast<uint64_t>(interfaces::pDevice),
                    hooks::endSceneOg);
    }

    hooks::HOOK(hookMap,
                27,
                reinterpret_cast<uint64_t>(&hooks::createMove),
                originalMap,
                hooks::createMoveHk,
                reinterpret_cast<uint64_t>(interfaces::clientMode),
                hooks::createMoveOg);

    // PLH::VFuncMap hookMap = {
    //     {27, reinterpret_cast<uint64_t>(&hooks::createMove)}};
    // PLH::VFuncMap originalMap;

    // createMoveHk = std::make_unique<PLH::VFuncSwapHook>(
    //     reinterpret_cast<uint64_t>(interfaces::clientMode), hookMap,
    //     &originalMap);

    // if (createMoveHk->hook()) {
    //   createMoveOg = originalMap[27];
    // }
}

void hooks::unhook() {
    if (createMoveHk) {
        createMoveHk->unHook();
    }
    if (ui::gameWindow && hooks::wndProcOg) {
        SetWindowLongPtrA(ui::gameWindow,
                          GWLP_WNDPROC,
                          reinterpret_cast<LONG_PTR>(hooks::wndProcOg));
    }
}