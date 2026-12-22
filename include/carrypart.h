/* SPDX-License-Identifier: GPL-3.0-or-later */
/* CARRYPART: the carry part InitJt starts in the attachment at JT + 0x900 (JT::PvAttachCarry, include/jt.h; its Carry_* methods and
   func_001CC9A8, func_001CD308 take it). Only the words this module's small functions use; Carry_Attach_file.cpp has its own local
   CARRY with the others (pjt at 0, source at 0x34, the acts at 0x94 to 0x9C, the attached object at 0xA0). Not include/carry.h's CARRY
   (an LO). C and C++. */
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

/* one of the two animations the part blends: its weight, the animation and the curves the hand follows at its start and end (func_001CC5E8) */
struct CARRYBLEND {
    /* 0x0 */ f32 g;
    /* 0x4 */ struct ASEG *paseg;
    u8 unknown_0x8[0x4];
    /* 0xC */ struct CRV *pcrvStart;
    /* 0x10 */ struct CRV *pcrvEnd;
};

struct CARRYPART {
    /* 0x0 */ struct JT *pjt;   /* Carry_Attach (the carry part's method): the player it hangs on */
    /* 0x4 */ void *ppasega;          /* func_001CC5E8 stores its third argument */
    /* 0x8 */ struct CARRYBLEND ablend[2]; /* func_001CC5E8 */
    /* 0x30 */ void *pasegbl;         /* func_001CC5E8 passes its address to EnsureAsegBlendDynamic */
    /* 0x34 */ struct LO *source; /* Carry_Attach: the object whose slot 32 gives the transform the carried object is parented to */
    /* 0x38 */ struct XF *pxfSource;  /* func_001CC5E8: the first transform above source's with six degrees of freedom */
    u8 unknown_0x3C[0x4];
    /* 0x40 */ struct MATRIX4 matBase; /* func_001CC5E8: source's transform in pxfSource */
    /* 0x80 */ void *actLook;   /* Carry_SetState: the act that drives pxfSource toward its rest value while the target is held at a point; -1 releases it */
    /* 0x84 */ struct LO *plo;  /* func_001CC9A8: func_001A5BF0 resolves it to its owning SO */
    /* 0x88 */ f32 sPath;       /* Carry_SetState: the arc length of the point of plo nearest to the player when plo is a curve */
    /* 0x8C */ struct LO *ploAnchor; /* Carry_SetState: plo, or the object func_001CCA40 finds for it */
    /* 0x90 */ s32 field_0x90;  /* the kind of plo, set by Carry_SetState: 0 a curve, 1 plain, 2 an anchor, -1 none; Carry_Init sets -1 */
    /* 0x94 */ void *act94;    /* Carry_Attach, Carry_Detach, func_001CD308 (methods of the part): the acts that hold the carried object, released together */
    /* 0x98 */ void *act98;
    /* 0x9C */ void *act9C;
    /* 0xA0 */ struct SO *attached; /* the carried object: Carry_Attach sets it, Carry_Detach and func_001CD308 clear it */
    /* 0xA4 */ s32 state;       /* Carry_Init sets -1; func_001CC9A8 tests 1 (guess: a state word) */
    /* 0xA8 */ f32 tState;      /* Carry_SetState stores the time of the state change */
};

/* what Carry_SDistStartCurves and Carry_SDistEndCurves take: the carry in the first word and a flat position at 0x10 */
struct CARRYPROBE {
    struct CARRYPART *pcarry;
    u8 unknown_0x4[0xC];
    /* 0x10 */ QW posFlat;
};
#endif
