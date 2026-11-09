#pragma once
#include "../../util/mem.hpp"

#include "../centity.hpp"

class IVEngineClient {
public:
    constexpr int GetLocalPlayerIndex() {
        return mem::callVFunc<int>(this, 12);
    }
};