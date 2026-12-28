/* SPDX-License-Identifier: GPL-3.0-or-later */
/* LAUNCH (src/vec-coin/), which ThrowBentleyBomb aims. C++ only. */
#ifndef SLY2_LAUNCH_H
#define SLY2_LAUNCH_H
#include "lo.h"
#include "clq.h"

/* a launcher: throws an object at a target (InitLaunch, LaunchSoAtTarget) */
struct LAUNCH : LO {
    /* 0x50 */ QW vecTarget;     /* the point aimed at, in the target's frame, or in the world when there is no target */
    /* 0x60 */ LO *ploTarget;
    u8 unknown_0x64[0xC];
    /* 0x70 */ CLQ clqLead;      /* the time to lead the target by, from the distance */
    u8 unknown_0x7C[0x4];
    /* 0x80 */ LM lmLead;
    u8 unknown_0x88[0x8];
    /* 0x90 */ CLQ clqDistance;  /* the distance to aim for, from the distance to the led target */
    u8 unknown_0x9C[0x4];
    /* 0xA0 */ LM lmDistance;
    /* 0xA8 */ LM lmSpin;        /* a random angular speed */
    /* 0xB0 */ f32 blend;        /* FCalculateMuzzleVelocity's: how much the shot arcs */
};

#endif
