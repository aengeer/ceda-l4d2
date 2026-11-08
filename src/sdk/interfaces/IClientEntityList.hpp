#pragma once
#include "../../util/memory.hpp"
#include "../centity.hpp"

class IClientEntityList {
public:
    constexpr IClientEntity* GetClientEntity(int entnum) {
        return mem::callVFunc<IClientEntity*>(this, 3, entnum);
    }
};