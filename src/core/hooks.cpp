#include "../context.hpp"

#include "hooks.hpp"
#include "interfaces.hpp"
#include "detours/createmove.hpp"

#include "polyhook2/Virtuals/VFuncSwapHook.hpp"

void hooks::setup() {
    PLH::VFuncMap hookMap = {
        {27, reinterpret_cast<uint64_t>(&hooks::createMove)}
    };
    PLH::VFuncMap originalMap;

    createMoveHk = std::make_unique<PLH::VFuncSwapHook>(
        reinterpret_cast<uint64_t>(interfaces::clientMode),
        hookMap,
        &originalMap);

    if (createMoveHk->hook()) {
        createMoveOg = originalMap[27];
    }
}

void hooks::unhook() {
    if (createMoveHk) {
        createMoveHk->unHook();
    }
}