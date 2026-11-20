#pragma once

#include "../hooks.hpp"

#include "../../log/log.hpp"

#include "../../context.hpp"

#include "../../ui/ui.hpp"

#include <mutex>

HRESULT __stdcall hooks::endScene(IDirect3DDevice9* pDevice) {
    logs::LOG("AAAA KAFIF");

    std::call_once(ui::once_flag, ui::setup);
    ui::draw();

    return PLH::FnCast(hooks::endSceneOg, &hooks::endScene)(pDevice);
}