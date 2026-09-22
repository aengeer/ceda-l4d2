#pragma once

namespace hooks {
void Setup() noexcept;

void Unhook() noexcept;

using AllocKeysValuesMemoryFn = void*(__thiscall*)(void*, const int) noexcept;
using PaintTraverseFn = void*(__thiscall*)(IVPanel * panel) noexcept;
using CreateMoveFn = bool(__thiscall*)(IClientModeShared*, float, CUserCmd*) noexcept;

AllocKeysValuesMemoryFn AllocKeysValuesMemoryOriginal = nullptr;
CreateMoveFn CreateMoveOriginal = nullptr;
PaintTraverseFn PaintTraverseOriginal = nullptr;

void* __stdcall AllocKeysValuesMemory(const int size) noexcept;
void* __stdcall PaintTraverse(IVPanel* panel) noexcept;
bool __stdcall CreateMove(float frameTime, CUserCmd* cUserCmd) noexcept;

}  // namespace hooks