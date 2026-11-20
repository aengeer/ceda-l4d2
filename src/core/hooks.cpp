#include "../context.hpp"

#include "polyhook2/Virtuals/VFuncSwapHook.hpp"

#include "interfaces.hpp"
#include "hooks.hpp"
#include "detours/createmove.hpp"
#include "detours/endscene.hpp"

void hooks::setup() {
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
}