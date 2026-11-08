#pragma once
#include <cstdint>
#include "../context.hpp"

#include "interfaces.hpp"
#include "../sdk/cusercmd.hpp"

#include "polyhook2/Virtuals/VFuncSwapHook.hpp"

namespace hooks {
    void setup();

    void unhook();

    inline std::unique_ptr<PLH::VFuncSwapHook> allocKeysValuesMemoryHk;
    inline std::unique_ptr<PLH::VFuncSwapHook> paintTraverseHk;
    inline std::unique_ptr<PLH::VFuncSwapHook> createMoveHk;

    inline uint64_t allocKeysValuesMemoryOg = 0;
    inline uint64_t paintTraverseOg = 0;
    inline uint64_t createMoveOg = 0;

    inline void* __fastcall allocKeysValuesMemory(const int size);
    inline void* __fastcall paintTraverse(IVPanel* panel);
    inline bool __fastcall createMove(void* ecx, void* edx, float frameTime, CUserCmd* cmd);

    // using allocKeysValuesMemoryFn = void*(__thiscall*)(void*, const int);
    // using paintTraverseFn = void*(__thiscall*)(IVPanel * panel);
    // using createMoveFn = bool(__thiscall*)(IClientModeShared*, float, CUserCmd*);

    // inline allocKeysValuesMemoryFn allocKeysValuesMemoryOriginal = nullptr;
    // inline createMoveFn createMoveOriginal = nullptr;
    // inline paintTraverseFn paintTraverseOriginal = nullptr;

}  // namespace hooks