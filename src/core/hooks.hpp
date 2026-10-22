#pragma once
#include "../context.hpp"
#include "interfaces.hpp"

namespace hooks {
    void setup();

    void unhook();

    using AllocKeysValuesMemoryFn = void*(__thiscall*)(void*, const int);
    using PaintTraverseFn = void*(__thiscall*)(IVPanel * panel);
    using CreateMoveFn = bool(__thiscall*)(IClientModeShared*, float, CUserCmd*);

    AllocKeysValuesMemoryFn AllocKeysValuesMemoryOriginal = nullptr;
    CreateMoveFn CreateMoveOriginal = nullptr;
    PaintTraverseFn PaintTraverseOriginal = nullptr;

    void* __stdcall AllocKeysValuesMemory(const int size);
    void* __stdcall PaintTraverse(IVPanel* panel);
    bool __stdcall CreateMove(float frameTime, CUserCmd* CUserCmd);

}  // namespace hooks