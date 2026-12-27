/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The effects that keep words of their own after RIP's 0xF0 bytes, by their retail names (src/rip): GLINT follows an object and faces the
   camera, FLYING is a projectile that leaves a hit mark, SMACK flies to a point of the screen, MATCH carries an object from its pose
   to another's. C++ only, but for GLINT. */
#ifndef SLY2_RIPKINDS_H
#define SLY2_RIPKINDS_H
#include "rip.h"

/* RIP::kind, what ConstructEffectOfKind makes; in brackets, the struct of the kind */
enum RIPKIND {
    RIPKIND_RISING = 0,       /* wanders upwards, and ends when it leaves its target (BUBLET) */
    RIPKIND_FALLING = 1,      /* falls, and leaves an impact when it enters its target (DROPLET) */
    RIPKIND_MESSAGE = 2,      /* explodes an object at a rate (REMIT) */
    RIPKIND_PROJECTILE = 3,   /* faces along its velocity and leaves a hit mark (FLYING) */
    RIPKIND_FACING = 4,       /* follows an object and faces the camera (GLINT) */
    RIPKIND_TUMBLING = 5,     /* flips as it falls and leaves a hit mark (LEAF) */
    RIPKIND_DELAYED = 6,      /* carries an object from its pose to another's (MATCH) */
    RIPKIND_IMPACT = 7,       /* only the shared functions: what a falling effect leaves */
    RIPKIND_SPINNING = 8,     /* bounces with its own radius, restitution and friction (SHRAPNEL) */
    RIPKIND_CAMERA_SPACE = 9, /* flies to a point of the screen (SMACK) */
    RIPKIND_HIT_MARK = 10     /* held on the object that was hit (STUCK) */
};

#ifdef __cplusplus
struct GLINT : RIP {
#else
struct GLINT {
    /* 0x00 */ struct RIP rip;
#endif
    /* 0xF0 */ struct LO *host;           /* MoveFacingEffect */
};

#ifdef __cplusplus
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
    /* 0x20 */ f32 velocityMin[3]; /* InitCameraSpaceEffect: the range of its random start velocity */
    u8 unknown_0x2C[0x4];
    /* 0x30 */ f32 velocityMax[3];
    u8 unknown_0x3C[0x4];
    /* 0x40 */ QW spinAxis;        /* DrawCameraSpaceEffect */
    /* 0x50 */ QW sizeCurve;       /* InitCameraSpaceEffect copies it over RIP::radius */
};

struct SMACK : RIP {
    /* 0xF0 */ SMACKFLIGHT *flight;
    u8 unknown_0xF4[0xC];
    /* 0x100 */ QW posCamera;      /* its place in camera space */
};

struct MATCH : RIP {
    /* 0xF0 */ QW turnAxis;        /* MoveDelayedEffect: it turns by turnAngle about this axis over its life */
    /* 0x100 */ f32 turnAngle;
    /* 0x104 */ LO *source;        /* LaunchMatch, UpdateMatch: the object whose pose it takes when it starts, 0 once it has; SetLootState sets it */
};

/* a spinning effect, kind 8 (PostShrapnelEmit, DrawSpinningEffect): it bounces off what it touches (HandleEffectContact) */
struct SHRAPNEL : RIP {
    /* 0xF0 */ f32 radiusBounce;   /* its own radius, scaled by RIP::radius's quadratic */
    /* 0xF4 */ f32 restitution;
    /* 0xF8 */ f32 friction;
};

/* a falling effect */
struct DROPLET : RIP {
    u8 unknown_0xF0[0x4];
    union {
        /* 0xF4 */ s32 oidImpact; /* CopyFallingEffectImpactShape: the object its impact shows, first by id */
        ALO *impactObject;        /* EndEffectWithImpact */
    };
};

/* a message effect: it sends its target a message at a rate */
struct REMIT : RIP {
    /* 0xF0 */ struct EXPL *target; /* ResolveEffectTarget finds it by id, SendEffectMessagesAtRate sends it the message */
    /* 0xF4 */ f32 rate;            /* ResolveEffectTarget: messages per second */
    /* 0xF8 */ f32 pending;         /* SendEffectMessagesAtRate: the messages due, with the fraction left over */
};

/* a tumbling effect (PostLeafEmit), without words of its own */
struct LEAF : RIP {
};
#endif
#endif
