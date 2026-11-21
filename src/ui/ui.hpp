#pragma once
#include "../context.hpp"

#include "render/RmlUi_Renderer_DX9.h"
#include "render/RmlUi_Platform_Win32.h"

namespace ui {
    void setup();
    void draw();

    inline unsigned short screenWidth;
    inline unsigned short screenHeight;

    inline HWND gameWindow;

    inline std::unique_ptr<RenderInterface_DX9> renderInterface;
    inline std::unique_ptr<SystemInterface_Win32> systemInterface;
    inline Rml::Context* context;
    inline bool running;

    inline std::once_flag once_flag;

    inline TextInputMethodEditor_Win32 ime_editor;

}