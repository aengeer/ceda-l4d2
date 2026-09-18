#pragma once
#include "../context.hpp"
#include "Offsets.hpp"
#include "sdk.hpp"
#include <atomic>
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
  inline const uint32_t m_iHealth() {
    return *(uint32_t *)(reinterpret_cast<std::uintptr_t>(this) +
                         Offsets::m_iHealth);
  }
  inline const uint32_t m_iTeamNum() {
    return *(uint32_t *)(reinterpret_cast<std::uintptr_t>(this) +
                         Offsets::m_iTeamNum);
  }
  inline const bool m_bLifeState() {
    return *(bool *)(reinterpret_cast<std::uintptr_t>(this) +
                     Offsets::m_bLifeState);
  }
  inline const bool m_bDormant() {
    return *(bool *)(reinterpret_cast<std::uintptr_t>(this) +
                     Offsets::m_bDormant);
  }
  inline const bool m_bGhost() {
    return *(bool *)(reinterpret_cast<std::uintptr_t>(this) +
                     Offsets::m_bGhost);
  }
  inline const Vector m_vecOrigin() {
    return *(Vector *)(reinterpret_cast<std::uintptr_t>(this) +
                       Offsets::m_vecOrigin);
  }
  inline const Matrix3x4 m_dwBoneMatrix() {
    return *(Matrix3x4 *)(reinterpret_cast<std::uintptr_t>(this) +
                          Offsets::m_dwBoneMatrix);
  }
};