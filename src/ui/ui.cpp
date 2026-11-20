#include "RmlUi/Core.h"
#include "RmlUi/Core/Context.h"
#include "RmlUi/Core/Core.h"
#include "RmlUi/Core/Element.h"
#include "RmlUi/Core/Math.h"
#include "RmlUi/Core/RenderInterface.h"
#include "RmlUi/Debugger.h"
#include "RmlUi/Debugger/Debugger.h"
#include "render/RmlUi_Platform_Win32.h"
#include "render/RmlUi_Renderer_DX9.h"

#include "../context.hpp"

#include "../core/interfaces.hpp"

#include "ui.hpp"
#include <winuser.h>
#include <memory>

void ui::setup() {
    screenWidth = GetSystemMetrics(SM_CXSCREEN);
    screenHeight = GetSystemMetrics(SM_CYSCREEN);

    renderInterface = std::make_unique<RenderInterface_DX9>(interfaces::pDevice);
    Rml::SetRenderInterface(renderInterface.get());

    systemInterface = std::make_unique<SystemInterface_Win32>();
    Rml::SetSystemInterface(systemInterface.get());

    Rml::Initialise();

    Rml::LoadFontFace("C:\\Windows\\Fonts\\arial.ttf", true);

    running = true;
    context = Rml::CreateContext("main", Rml::Vector2i(screenWidth, screenHeight));
    if (context) {
        {
            Rml::ElementDocument* document =
                context->LoadDocument("G:\\Development\\C++\\ceda-l4d2\\src\\ui\\window.rml");
            document->Show();
        }

        // Rml::Debugger::Initialise(context);
        // Rml::Debugger::SetVisible(false);
    }
}

void ui::draw() {
    renderInterface->SetViewport(screenWidth, screenHeight);
    if (context && interfaces::pDevice) {
        IDirect3DStateBlock9* stateBlock;

        if (SUCCEEDED(interfaces::pDevice->CreateStateBlock(D3DSBT_ALL, &stateBlock))) {
            stateBlock->Capture();

            interfaces::pDevice->SetVertexShader(nullptr);
            interfaces::pDevice->SetPixelShader(nullptr);

            IDirect3DSurface9* oldRenderTarget = nullptr;
            interfaces::pDevice->GetRenderTarget(0, &oldRenderTarget);

            IDirect3DSurface9* backBuffer = nullptr;
            if (SUCCEEDED(interfaces::pDevice
                              ->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &backBuffer))) {
                interfaces::pDevice->SetRenderTarget(0, backBuffer);
                backBuffer->Release();
            }

            interfaces::pDevice->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);

            if (running) {
                context->Update();
                renderInterface->BeginFrame();
                context->Render();
                renderInterface->EndFrame();

                if (GetAsyncKeyState(VK_INSERT) & 0x8000) {
                    running = false;
                }
            }

            if (!running && GetAsyncKeyState(VK_INSERT) & 0x8000) {
                running = true;
            }

            if (oldRenderTarget) {
                interfaces::pDevice->SetRenderTarget(0, oldRenderTarget);
                oldRenderTarget->Release();
            }

            stateBlock->Apply();
            stateBlock->Release();
        }
    }
}