#include "../context.hpp"

#include "hooks.hpp"
#include "interfaces.hpp"

#include "polyhook2/Virtuals/VFuncSwapHook.hpp"

void hooks::setup() {
    // createMoveHk = std::make_unique<PLH::VFuncSwapHook>(reinterpret_cast<uint64_t>(interfaces::clientMode), 27, reinterpret_cast<uint64_t>(&createMove), &createMoveOg);
}

void hooks::unhook() {
}