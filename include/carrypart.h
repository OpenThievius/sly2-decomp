/* SPDX-License-Identifier: GPL-3.0-or-later */
/* CARRYPART: the carry part InitJt starts in the attachment at JT + 0x900 (JT::PvAttachCarry, include/jt.h; its Carry_* methods and
   Carry_NIgnoreIntersection, Carry_PutDown take it). Not include/carry.h's CARRY (an LO). C and C++. */
#ifndef SLY2_CARRYPART_H
#define SLY2_CARRYPART_H
#include "types.h"
#include "sly2.h"

struct LO;
struct SO;
struct JT;
struct ASEG;
struct CRV;
struct XF;
struct ASEGA;

/* CARRYPART::kind, what the reach is aimed at (Carry_SetState sets it) */
#define CARRYKIND_NONE (-1)
#define CARRYKIND_CURVE 0  /* the nearest point of a curve */
#define CARRYKIND_OBJECT 1 /* ploAnchor's position */
#define CARRYKIND_ANCHOR 2 /* ploAnchor's position and rotation */

/* one of the two animations the part blends: its weight, the animation and the curves the hand follows at its start and end (Carry_InitReach) */
struct CARRYBLEND {
    /* 0x0 */ f32 g;
    /* 0x4 */ struct ASEG *paseg;
    u8 unknown_0x8[0x4];
    /* 0xC */ struct CRV *pcrvStart;
    /* 0x10 */ struct CRV *pcrvEnd;
};

struct CARRYPART {
    /* 0x0 */ struct JT *pjt;   /* Carry_Attach (the carry part's method): the player it hangs on */
    /* 0x4 */ struct ASEGA **ppasega;  /* Carry_InitReach stores its third argument */
    /* 0x8 */ struct CARRYBLEND ablend[2]; /* Carry_InitReach */
    /* 0x30 */ void *pasegbl;         /* Carry_InitReach passes its address to EnsureAsegBlendDynamic */
    /* 0x34 */ struct LO *source; /* Carry_Attach: the object whose slot 32 gives the transform the carried object is parented to */
    /* 0x38 */ struct XF *pxfSource;  /* Carry_InitReach: the first transform above source's with six degrees of freedom */
    u8 unknown_0x3C[0x4];
    /* 0x40 */ struct MATRIX4 matBase; /* Carry_InitReach: source's transform in pxfSource */
    /* 0x80 */ void *actLook;   /* Carry_SetState: the act that drives pxfSource toward its rest value while the target is held at a point; -1 releases it */
    /* 0x84 */ struct LO *plo;  /* Carry_NIgnoreIntersection: PsoFromLo resolves it to its owning SO */
    /* 0x88 */ f32 sPath;       /* Carry_SetState: the arc length of the point of plo nearest to the player when plo is a curve */
    /* 0x8C */ struct LO *ploAnchor; /* Carry_SetState: plo, or the object PloFindCarryAnchor finds for it */
    /* 0x90 */ s32 kind;        /* a CARRYKIND_ value */
    /* 0x94 */ void *act94;    /* Carry_Attach, Carry_Detach, Carry_PutDown (methods of the part): the acts that hold the carried object, released together */
    /* 0x98 */ void *act98;
    /* 0x9C */ void *act9C;
    /* 0xA0 */ struct SO *attached; /* the carried object: Carry_Attach sets it, Carry_Detach and Carry_PutDown clear it */
    /* 0xA4 */ s32 state;       /* Carry_Init sets -1; Carry_NIgnoreIntersection tests 1 (guess: a state word) */
    /* 0xA8 */ f32 tState;      /* Carry_SetState stores the time of the state change */
};

#ifdef __cplusplus
#include "lo.h"
/* an object of class 0x14, which a carry can hang on */
struct CARRYANCHOR : LO {
    u8 unknown_0x50[0x90];
    /* 0xE0 */ u32 grfPlayers; /* the players that may, tested against JT::field_0x1000 */
};
#endif

/* what Carry_SDistStartCurves and Carry_SDistEndCurves take: the carry in the first word and a flat position at 0x10 */
struct CARRYPROBE {
    struct CARRYPART *pcarry;
    u8 unknown_0x4[0xC];
    /* 0x10 */ QW posFlat;
};
#endif
