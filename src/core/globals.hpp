#pragma once

#include "../sdk/interfaces/icliententitylist.hpp"

class CEntity;
namespace globals {

    inline IClientEntity *clientEntity = nullptr;

    CEntity *getLocalPlayer();

}