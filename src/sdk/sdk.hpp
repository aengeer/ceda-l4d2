#pragma once

#include <cstddef>
template <typename T, typename... Args>

inline T CallVFunc(void *thisPtr, size_t index, Args... args) noexcept {
  void **vtable = *reinterpret_cast<void ***>(thisPtr);

  using Fn = T (*)(void *, Args...);
  Fn targetFunc = reinterpret_cast<Fn>(vtable[index]);

  return targetFunc(thisPtr, args...);
}

class IEngineClient {
public:
  enum indices : size_t { GETSCREENSIZE = 5, GETLOCALPLAYER = 12 };

  virtual void GetScreenSize(int &width, int &height) {
    CallVFunc<void, int &, int &>(this, GETSCREENSIZE, width, height);
  }
  virtual void GetLocalPlayer() { CallVFunc<void>(this, GETLOCALPLAYER, NULL); }
};

class ISurface {
public:
};

namespace Interfaces {
IEngineClient *Engine = nullptr;
}
