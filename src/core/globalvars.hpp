#pragma once
#include "../sdk/interfaces/icliententitylist.hpp"

class CEntity;
namespace globalvars {

    inline IClientEntity* localPlayer = nullptr;

    void updateLocalPlayer();

}