#pragma once

#include "cvector.hpp"

class CUserCmd {
public:
    enum ECommandButton : int {
        IN_ATTACK = (1 << 0),
        IN_JUMP = (1 << 1),
        IN_DUCK = (1 << 2),
        IN_FORWARD = (1 << 3),
        IN_BACK = (1 << 4),
        IN_USE = (1 << 5),
        IN_CANCEL = (1 << 6),
        IN_LEFT = (1 << 7),
        IN_RIGHT = (1 << 8),
        IN_MOVELEFT = (1 << 9),
        IN_MOVERIGHT = (1 << 10),
        IN_SECOND_ATTACK = (1 << 11),
        IN_RUN = (1 << 12),
        IN_RELOAD = (1 << 13),
        IN_LEFT_ALT = (1 << 14),
        IN_RIGHT_ALT = (1 << 15),
        IN_SCORE = (1 << 16),
        IN_SPEED = (1 << 17),
        IN_WALK = (1 << 18),
        IN_ZOOM = (1 << 19),
        IN_FIRST_WEAPON = (1 << 20),
        IN_SECOND_WEAPON = (1 << 21),
        IN_BULLRUSH = (1 << 22),
        IN_FIRST_GRENADE = (1 << 23),
        IN_SECOND_GRENADE = (1 << 24),
        IN_MIDDLE_ATTACK = (1 << 25)
    };

    void* vmt;
    int commandNumber;      // +0x04
    int tickCount;          // +0x08
    CVector3D viewAngles;   // +0x0C
    float forwardMove;      // +0x18
    float sideMove;         // +0x1C
    float upMove;           // +0x20
    int buttons;            // +0x24
    unsigned char impulse;  // +0x28
    int weaponSelect;       // +0x2C
    int weaponSubtype;      // +0x30
    int randomSeed;         // +0x34
    short mouseDeltaX;      // +0x38
    short mouseDeltaY;      // +0x3A
    bool hasBeenPredicted;  // +0x3C
};