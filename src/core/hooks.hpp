#pragma once
#include "../context.hpp"

#include "../sdk/cusercmd.hpp"
#include "interfaces.hpp"

#include "polyhook2/Virtuals/VFuncSwapHook.hpp"

namespace hooks {
    void setup();

    inline void HOOK(PLH::VFuncMap& hookMap,
                     size_t index,
                     uint64_t funcAddress,
                     PLH::VFuncMap& originalMap,
                     std::unique_ptr<PLH::VFuncSwapHook>& hk,
                     uint64_t classAddress,
                     uint64_t& originalFunction) {
        hookMap = {
            {static_cast<unsigned short>(index), funcAddress}
        };

        hk = std::make_unique<PLH::VFuncSwapHook>(classAddress, hookMap, &originalMap);

        if (hk->hook()) {
            originalFunction = originalMap[static_cast<unsigned short>(index)];
        }
    };

    void unhook();

    inline PLH::VFuncMap hookMap;
    inline PLH::VFuncMap originalMap;

    inline std::unique_ptr<PLH::VFuncSwapHook> allocKeysValuesMemoryHk;
    inline std::unique_ptr<PLH::VFuncSwapHook> paintTraverseHk;
    inline std::unique_ptr<PLH::VFuncSwapHook> createMoveHk;
    inline std::unique_ptr<PLH::VFuncSwapHook> endSceneHk;
    inline std::unique_ptr<PLH::VFuncSwapHook> lockCursorHk;

    inline uint64_t allocKeysValuesMemoryOg = 0;
    inline uint64_t paintTraverseOg = 0;
    inline uint64_t createMoveOg = 0;
    inline uint64_t endSceneOg = 0;
    inline uint64_t lockCursorOg = 0;

    inline WNDPROC wndProcOg;

    inline void __fastcall lockCursor(void* ecx, void* edx);
    inline void* __fastcall allocKeysValuesMemory(const int size);
    inline void* __fastcall paintTraverse(IVPanel* panel);
    inline bool __fastcall createMove(void* ecx, void* edx, float frameTime, CUserCmd* cmd);
    inline HRESULT __stdcall endScene(IDirect3DDevice9* pDevice);
    inline LRESULT CALLBACK wndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

    inline IDirect3DDevice9* pDevice = nullptr;
    inline IDirect3D9* pD3D = Direct3DCreate9(D3D_SDK_VERSION);

    // using allocKeysValuesMemoryFn = void*(__thiscall*)(void*, const int);
    // using paintTraverseFn = void*(__thiscall*)(IVPanel * panel);
    // using createMoveFn = bool(__thiscall*)(IClientModeShared*, float, CUserCmd*);

    // inline allocKeysValuesMemoryFn allocKeysValuesMemoryOriginal = nullptr;
    // inline createMoveFn createMoveOriginal = nullptr;
    // inline paintTraverseFn paintTraverseOriginal = nullptr;

}  // namespace hooks