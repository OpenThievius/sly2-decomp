/* SPDX-License-Identifier: GPL-3.0-or-later */
/* XMG, the contact of one of Sly's feet (SLY::xmgLeft, xmgRight): where the heel is while the ball of the foot touches the ground.
   RebuildJtXmg fills it, FMatchJtXmg and MatchJtXmgRail read it. C++ only. */
#ifndef SLY2_XMG_H
#define SLY2_XMG_H
#include "types.h"
struct ASEG;
struct XMG {
    /* 0x00 */ struct ASEG *paseg; /* the animation it was built for */
    /* 0x04 */ s32 fRail;          /* 1 when the edge through posA meets the sphere at posB */
    /* 0x08 */ f32 radius;
    u8 unknown_0xC[0x4];
    union {
        /* 0x10 */ QW posA;
        f32 ds;                   /* MatchJtXmgRail: how far along the rail from the player to aim (its first word) */
    };
    /* 0x20 */ QW posB;
    /* 0x30 */ QW posClip[2];      /* the two ends of the clipped edge */
    /* 0x50 */ QW posBottom;       /* posB less the radius along z */
};
#endif
