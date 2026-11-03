#pragma once
#include <cstdint>
#include "../hooks.hpp"
#include "../interfaces.hpp"
#include "polyhook2/Misc.hpp"
#include "../globals.hpp"

bool __stdcall hooks::createMove(float frameTime, CUserCmd* cmd) {
    const bool result = PLH::FnCast(reinterpret_cast<uint64_t>(hooks::createMove), &hooks::createMoveOg);

    if (!cmd || !cmd->commandNumber) {
        return result;
    }

    CEntity* localPlayer = globals::getLocalPlayer();

    if (localPlayer && localPlayer->isAlive)

        return false;
}
