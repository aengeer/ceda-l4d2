#pragma once

#include <cstddef>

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
