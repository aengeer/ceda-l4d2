#pragma once
#include "../context.hpp"

namespace Netvars {

    constexpr std::uintptr_t m_iHealth = 0xFF;
    constexpr std::uintptr_t m_iTeamNum = 0xFF;
    constexpr std::uintptr_t m_bLifeState = 0xFF;
    constexpr std::uintptr_t m_bDormant = 0xFF;
    constexpr std::uintptr_t m_bGhost = 0xFF;
    constexpr std::uintptr_t m_vecOrigin = 0xFF;
    constexpr std::uintptr_t m_dwBoneMatrix = 0xFF;
    constexpr std::uintptr_t m_hActiveWeapon = 0xFF;
    constexpr std::uintptr_t m_weaponID = 0xFF;
    constexpr std::uintptr_t m_hOwnerEntity = 0xFF;

}  // namespace Offsets