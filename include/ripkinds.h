/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The effects that keep words of their own after RIP's 0xF0 bytes, by their retail names (src/rip): GLINT follows an object and faces the
   camera, FLYING is a projectile that leaves a hit mark, SMACK flies to a point of the screen, MATCH carries an object from its pose
   to another's. C++ only. */
#ifndef SLY2_RIPKINDS_H
#define SLY2_RIPKINDS_H
#include "rip.h"

struct GLINT : RIP {
    /* 0xF0 */ LO *host;           /* MoveFacingEffect */
};

struct FLYING : RIP {
    union {
        /* 0xF0 */ s32 oidHitMark; /* CopyEffectSourceIds: the object its hit mark shows, first by id */
        ALO *hitMarkObject;        /* HandleEffectImpact */
    };
    /* 0xF4 */ s32 facesCamera;    /* DrawProjectileEffect */
};

struct SMACKFLIGHT {
    /* 0x00 */ QW posEnd;          /* ProjectSmackTransform: where the flight in camera space ends, and the velocity there */
    /* 0x10 */ QW velocityEnd;
    u8 unknown_0x20[0x20];
    /* 0x40 */ QW spinAxis;        /* DrawCameraSpaceEffect */
};

struct SMACK : RIP {
    /* 0xF0 */ SMACKFLIGHT *flight;
    u8 unknown_0xF4[0xC];
    /* 0x100 */ QW posCamera;      /* its place in camera space */
};

struct MATCH : RIP {
    /* 0xF0 */ QW turnAxis;        /* MoveDelayedEffect: it turns by turnAngle about this axis over its life */
    /* 0x100 */ f32 turnAngle;
};
#endif
