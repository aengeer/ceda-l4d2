#include "hacks.hpp"
#include "../sdk/cusercmd.hpp"
#include "../core/globals.hpp"
#include "../core/interfaces.hpp"

void hacks::misc::runBunnyhop(CUserCmd* cmd) {
    CEntity* localPlayer = globals::getLocalPlayer();

    if (!(localPlayer->GetFlags() & CEntity::FL_ONGROUND)) {
        cmd->buttons &= ~CUserCmd::IN_JUMP;
    }
}