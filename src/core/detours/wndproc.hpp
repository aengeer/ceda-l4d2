#pragma once

#include "../../context.hpp"

#include "../hooks.hpp"
#include "../interfaces.hpp"

#include "../../ui/ui.hpp"

LRESULT CALLBACK hooks::wndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (uMsg == WM_KEYUP && wParam == VK_INSERT) {
        ui::running = !ui::running;
    }

    if (ui::running) {
        RmlWin32::WindowProcedure(ui::context, ui::ime_editor, hWnd, uMsg, wParam, lParam);
        return 1;
    }

    return CallWindowProcA(hooks::wndProcOg, hWnd, uMsg, wParam, lParam);
}