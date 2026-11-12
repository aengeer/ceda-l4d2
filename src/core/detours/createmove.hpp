#pragma once

#include "../../features/misc.hpp"
#include "../globals.hpp"
#include "../hooks.hpp"
#include "../interfaces.hpp"

#include "polyhook2/Misc.hpp"

bool __fastcall hooks::createMove(void* ecx, void* edx, float frameTime, CUserCmd* cmd) {
    if (!cmd || !cmd->commandNumber) {
        return PLH::FnCast(hooks::createMoveOg, &hooks::createMove)(ecx, edx, frameTime, cmd);
    }

    const bool result =
        PLH::FnCast(hooks::createMoveOg, &hooks::createMove)(ecx, edx, frameTime, cmd);

    CEntity* localPlayer = globals::getLocalPlayer();

    if (localPlayer && localPlayer->isAlive()) {
        misc::runBunnyhop(cmd);
    }

    return result;
}
