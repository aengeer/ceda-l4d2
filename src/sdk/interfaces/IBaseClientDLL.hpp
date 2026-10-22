#pragma once

#include "../cclientclass.hpp"
#include "../../util/memory.hpp"

class IBaseClientDLL {
public:
    constexpr CClientClass* GetAllClasses() {
        return mem::callVFunc<CClientClass*>(this, 0xcafeed);
    }
};
