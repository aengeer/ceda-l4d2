#include "misc.hpp"
#include "../core/globals.hpp"
#include "../core/interfaces.hpp"
#include "../sdk/cusercmd.hpp"

void misc::runBunnyhop(CUserCmd *cmd) {
    CEntity *localPlayer = globals::getLocalPlayer();

    if (!(localPlayer->GetFlags() & CEntity::FL_ONGROUND)) {
        cmd->buttons &= ~CUserCmd::IN_JUMP;
    }
}