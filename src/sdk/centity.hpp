#pragma once
#include "../core/netvars.hpp"
#include "../core/interfaces.hpp"
#include "../util/memory.hpp"

class CEntity {
public:
    enum flags : int {
        FL_ONGROUND = (1 << 0),
        FL_DUCKING = (1 << 1),
        FL_ANIMDUCKING = (1 << 2),
        FL_WATERJUMP = (1 << 3),
        FL_ONTRAIN = (1 << 4),
        FL_INRAIN = (1 << 5),
        FL_FROZEN = (1 << 6),
        FL_ATCONTROLS = (1 << 7),
        FL_CLIENT = (1 << 8),
        FL_FAKECLIENT = (1 << 9),
        FL_INWATER = (1 << 10),
        FL_FLY = (1 << 11),
        FL_SWIM = (1 << 12),
        FL_CONVEYOR = (1 << 13),
        FL_NPC = (1 << 14),
        FL_GODMODE = (1 << 15),
        FL_NOTARGET = (1 << 16),
        FL_AIMTARGET = (1 << 17),
        FL_PARTIALGROUND = (1 << 18),
        FL_STATICPROP = (1 << 19),
        FL_GRAPHED = (1 << 20),
        FL_GRENADE = (1 << 21),
        FL_STEPMOVEMENT = (1 << 22),
        FL_DONTTOUCH = (1 << 23),
        FL_BASEVELOCITY = (1 << 24),
        FL_WORLDBRUSH = (1 << 25),
        FL_OBJECT = (1 << 26),
        FL_KILLME = (1 << 27),
        FL_ONFIRE = (1 << 28),
        FL_DISSOLVING = (1 << 29),
        FL_TRANSRAGDOLL = (1 << 30),
        FL_UNBLOCKABLE_BY_PLAYER = (1 << 31)
    };

    enum EWeaponType : int {
        WEAPONTYPE_KNIFE = 0,
        WEAPONTYPE_PISTOL = 1,
        WEAPONTYPE_SUBMACHINEGUN = 2,
        WEAPONTYPE_RIFLE = 3,
        WEAPONTYPE_SHOTGUN = 4,
        WEAPONTYPE_SNIPER = 5,
        WEAPONTYPE_MACHINEGUN = 6,
        WEAPONTYPE_C4 = 7,
        WEAPONTYPE_PLACEHOLDER = 8,
        WEAPONTYPE_GRENADE = 9,
        WEAPONTYPE_HEALTHSHOT = 11,
        WEAPONTYPE_FISTS = 12,
        WEAPONTYPE_BREACHCHARGE = 13,
        WEAPONTYPE_BUMPMINE = 14,
        WEAPONTYPE_TABLET = 15,
        WEAPONTYPE_MELEE = 16
    };

    NETVAR(m_bSpotted, "CBaseEntity->m_bSpotted", bool)
};

// all written indices here is 0xcafeed cause I dont know them lol :smiling_imp:

class IClientUnknown {
public:
    constexpr CEntity* GetBaseEntity() {
        return mem::callVFunc<CEntity*>(this, 0xcafeed);
    }
};

class IClientRenderable {
public:
    constexpr IClientRenderable* GetIClientUnknown() {
        return mem::callVFunc<IClientRenderable*>(this, 0xcafeed);
    }
};

class CModel {
public:
};
