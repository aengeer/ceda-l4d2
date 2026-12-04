#pragma once

#include "../hooks.hpp"
#include "../interfaces.hpp"

#include "../../context.hpp"

#include "../../util/mem.hpp"

#include "../../ui/ui.hpp"

#include "polyhook2/Misc.hpp"

void __fastcall hooks::lockCursor(void* ecx, void* edx) {
    if (ui::running) {
        interfaces::surface->UnlockCursor();
        return;
    }

    return PLH::FnCast(hooks::lockCursorOg, &hooks::lockCursor)(ecx, edx);
}
