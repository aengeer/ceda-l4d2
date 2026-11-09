#pragma once

#include "../cclientclass.hpp"
#include "../../util/mem.hpp"

class IBaseClientDLL {
public:
    constexpr CClientClass* GetAllClasses() {
        return mem::callVFunc<CClientClass*>(this, 7);
    }
};
