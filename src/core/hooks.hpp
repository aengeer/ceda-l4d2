#pragma once
#include "../context.hpp"
#include "interfaces.hpp"
#include "../sdk/cusercmd.hpp"
namespace hooks {
    void setup();

    void unhook();

    using allocKeysValuesMemoryFn = void*(__thiscall*)(void*, const int);
    using paintTraverseFn = void*(__thiscall*)(IVPanel * panel);
    using createMoveFn = bool(__thiscall*)(IClientModeShared*, float, CUserCmd*);

    inline allocKeysValuesMemoryFn allocKeysValuesMemoryOriginal = nullptr;
    inline createMoveFn createMoveOriginal = nullptr;
    inline paintTraverseFn paintTraverseOriginal = nullptr;

    inline void* __stdcall allocKeysValuesMemory(const int size);
    inline void* __stdcall paintTraverse(IVPanel* panel);
    inline bool __stdcall createMove(float frameTime, CUserCmd* );

}  // namespace hooks