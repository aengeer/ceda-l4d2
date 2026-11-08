#pragma once
#include "../../util/memory.hpp"

#include "../centity.hpp"

class IVEngineClient {
public:
    constexpr int GetLocalPlayerIndex() {
        return mem::callVFunc<int>(this, 12);
    }
};