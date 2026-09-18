#pragma once
#include "../context.hpp"
#include "Offsets.hpp"
#include "sdk.hpp"
#include <cstdint>

class IHandleEntity {
public:
  virtual ~IHandleEntity() {}
};

class IClientUnknown {
public:
  virtual ~IClientUnknown() {}
};

class IClientThinkable {
public:
  virtual ~IClientThinkable() {}
};

class IClientRenderable {
public:
  virtual ~IClientRenderable() {}
};

class IClientNetworkable {
public:
  virtual ~IClientNetworkable() {}
};

class IClientEntity : public IClientUnknown,
                      public IClientNetworkable,
                      public IClientRenderable,
                      public IClientThinkable {
public:
  virtual ~IClientEntity() {}
};

class CBaseEntity : IClientEntity {
public:
};