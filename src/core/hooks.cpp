#include "hooks.hpp"
#include <cstdint>
#include <memory>

#include "../../build/_deps/polyhook_2-src/polyhook2/Virtuals/VFuncSwapHook.hpp"
#include "../context.hpp"
#include "interfaces.hpp"

void hooks::setup() {
    // createMoveHk = std::make_unique<PLH::VFuncSwapHook>(reinterpret_cast<uint64_t>(interfaces::clientMode), 27, reinterpret_cast<uint64_t>(&createMove), &createMoveOg);
}

void hooks::unhook() {
}