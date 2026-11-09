#pragma once
#include "../context.hpp"

#include "../sdk/cusercmd.hpp"
#include "interfaces.hpp"

#include "polyhook2/Virtuals/VFuncSwapHook.hpp"

namespace hooks {
void setup();

inline void HOOK(std::unique_ptr<PLH::VFuncSwapHook> &hk,
                 PLH::VFuncMap &hookMap, PLH::VFuncMap &originalMap,
                 size_t index, uint64_t funcAddress, uint64_t classAddress,
                 uint64_t originalFunction) {

  hookMap = {{static_cast<unsigned short>(index), funcAddress}};

  hk =
      std::make_unique<PLH::VFuncSwapHook>(classAddress, hookMap, &originalMap);

  if (hk->hook()) {
    originalFunction = originalMap[index];
  }
};

void unhook();

inline PLH::VFuncMap hookMap;
inline PLH::VFuncMap originalMap;

inline std::unique_ptr<PLH::VFuncSwapHook> allocKeysValuesMemoryHk;
inline std::unique_ptr<PLH::VFuncSwapHook> paintTraverseHk;
inline std::unique_ptr<PLH::VFuncSwapHook> createMoveHk;

inline uint64_t allocKeysValuesMemoryOg = 0;
inline uint64_t paintTraverseOg = 0;
inline uint64_t createMoveOg = 0;

inline void *__fastcall allocKeysValuesMemory(const int size);
inline void *__fastcall paintTraverse(IVPanel *panel);
inline bool __fastcall createMove(void *ecx, void *edx, float frameTime,
                                  CUserCmd *cmd);

// using allocKeysValuesMemoryFn = void*(__thiscall*)(void*, const int);
// using paintTraverseFn = void*(__thiscall*)(IVPanel * panel);
// using createMoveFn = bool(__thiscall*)(IClientModeShared*, float, CUserCmd*);

// inline allocKeysValuesMemoryFn allocKeysValuesMemoryOriginal = nullptr;
// inline createMoveFn createMoveOriginal = nullptr;
// inline paintTraverseFn paintTraverseOriginal = nullptr;

} // namespace hooks