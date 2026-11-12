#include "globals.hpp"
#include "interfaces.hpp"

#include "../sdk/interfaces/ivengineclient.hpp"

CEntity *globals::getLocalPlayer() {
    CEntity *localPlayer = nullptr;

    if (!interfaces::engine && !interfaces::entityList) {
        clientEntity = nullptr;
    }

    const int localPlayerIndex = interfaces::engine->GetLocalPlayerIndex();

    if (localPlayerIndex <= 0) {
        clientEntity = nullptr;
    }

    clientEntity = interfaces::entityList->GetClientEntity(localPlayerIndex);

    localPlayer = static_cast<CEntity *>(clientEntity);

    return localPlayer;
}