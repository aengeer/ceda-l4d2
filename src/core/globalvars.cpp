#include "globalvars.hpp"
#include "interfaces.hpp"
#include "../sdk/interfaces/ivengineclient.hpp"
void globalvars::updateLocalPlayer() {
    if (!interfaces::engine && !interfaces::entityList) {
        localPlayer = nullptr;
        return;
    }

    const int localPlayerIndex = interfaces::engine->GetLocalPlayerIndex();

    if (localPlayerIndex <= 0) {
        localPlayer = nullptr;
        return;
    }
    localPlayer = interfaces::entityList->GetClientEntity(localPlayerIndex);
}