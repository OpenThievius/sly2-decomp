/* SPDX-License-Identifier: GPL-3.0-or-later */
/* ATTACH, the record of the player's attach step (InitAttach 0x191090 sets it up, LoadAttach 0x1910F8 loads it, StartAttach picks
   a kind and a target, FAttachGroundTarget chooses one from the world's target list, ForgetJtGuards makes the guards forget the
   player). The size is not known; the fields are those these five functions read or write. The sub-objects are named after the
   function that takes their address. C++ only. */
#ifndef SLY2_ATTACH_H
#define SLY2_ATTACH_H
#include "sly.h"
#include "sw.h"

struct TN;

struct ATTACH {
    /* 0x000 */ SLY *pjt;       /* InitAttach (its argument); every function reads it as the player */
    /* 0x004 */ f32 t;          /* StartAttach: the clock at the start */
    /* 0x008 */ s32 kind;       /* StartAttach; InitAttach sets -1 */
    /* 0x00C */ s32 field_0x0C; /* the substate (SetAttachSubstate); InitAttach sets -1 */
    /* 0x010 */ f32 tSubstate;  /* SetAttachSubstate: the clock at the last change */
    /* 0x014 */ LO *ptarget;    /* StartAttach: the target object (FAttachGroundTarget passes the candidate's) */
    /* 0x018 */ s32 imember;    /* StartAttach: the target's member index (AddAttachSafePoint passes it to AddSafePointOnMember) */
    /* 0x01C */ f32 u;          /* SetAttachSubstate: FindCrvClosestPointAll stores the curve parameter, EvaluateCrvFromU takes it */
    /* 0x020 */ f32 value;      /* AddAttachSafePoint passes it to AddSafePointOnMember (kinds 3, 0 and 13) */
    /* 0x024 */ s32 fReverse;   /* kind 3: the player moves toward the curve's start (UpdateAttachMotion); SetAttachSubstate sets it from the heading */
    /* 0x028 */ s32 dirStick;   /* kind 3: the way along the curve the stick last chose, 0 forward, 1 back, -1 none (UpdateAttachMotion) */
    /* 0x02C */ s32 field_0x2C; /* SetAttachSubstate sets -1; SetJtHfdk keeps its HFDK here */
    /* 0x030 */ f32 tHfdk;      /* SetJtHfdk: the clock when field_0x2C last changed */
    /* 0x034 */ s32 field_0x34; /* SetAttachSubstate clears it */
    u8 unknown_0x38[0x8];
    /* 0x040 */ VECTOR posTarget; /* GetAttachCpdefi: the point the camera looks at */
    /* 0x050 */ f32 speed;        /* GetAttachCpdefi: how far ahead along the curve that point lies */
    /* 0x054 */ void *apaseg[5]; /* PasegAttachBase (the attach's own reader): the animation segment of the kind (0: [0], or [3] for sub-kind 5; 1: [1]; 8: [4] for sub-kinds 9 and 10, the secondary one); [2] is not read there */
    /* 0x068 */ TN *ptn;        /* LoadAttach: PloNew(0xF, 0, 0x148, -1); ResetJtDynamicTunnel reads its tunnel from here */
    u8 unknown_0x6C[0x4];
    /* 0x070 */ u8 blendA[0x100]; /* LoadAttach: BuildPlainBlend's second argument, with the quadword at 0x170 */
    union {
        /* 0x170 */ QW vecBlendA;
        /* 0x170 */ struct ASEG *apasegBlendA[4]; /* the same: SetAttachSubstate plays the four segments */
    };
    /* 0x180 */ u8 runA[0x4];     /* InitAttach and LoadAttach take its address (InitRunBlend, PostStepLoadRun) */
    /* 0x184 */ struct ASEG *pasegRunA; /* SetAttachSubstate (substate 4, kind 1) */
    u8 unknown_0x188[0xA8];
    /* 0x230 */ struct SM *psmRope;         /* SetAttachSubstate (kind 1), played as an SM */
    /* 0x234 */ struct ASEG *pasegRopeHang; /* the same (kind 4) */
    /* 0x238 */ struct ASEG *pasegPole;     /* the same (kind 3) */
    u8 unknown_0x23C[0x4];
    /* 0x240 */ u8 runB[0x4];    /* InitAttach and LoadAttach take its address (InitRunBlend, PostStepLoadRun) */
    /* 0x244 */ struct ASEG *pasegRunB; /* SetAttachSubstate (substate 4, kind 3) */
    u8 unknown_0x248[0x18];
    /* 0x260 */ f32 field_0x260; /* GetAttachRopeSlide passes this as the second SMP value to GSmooth */
    u8 unknown_0x264[0x3C];
    /* 0x2A0 */ f32 field_0x2A0; /* GetAttachRopeSlide passes this as the first SMP value to GSmooth */
    u8 unknown_0x2A4[0x4C];
    /* 0x2F0 */ u8 asegblA[0x24]; /* LoadAttach: EnsureAsegBlendDynamic's fifth argument */
    union {
        /* 0x314 */ u8 asegblB[0x4];           /* LoadAttach: its last argument, where the blend goes */
        /* 0x314 */ struct ASEG *pasegSwing;   /* the same: SetAttachSubstate plays it (kind 3) */
    };
    /* 0x318 */ f32 uLean;  /* JT::uAttachLean: SetAttachSubstate clears both */
    /* 0x31C */ f32 duLean;
    /* 0x320 */ struct ASEG *pasegRail;     /* SetAttachSubstate (kinds 6 and 7) */
    /* 0x324 */ struct ASEG *pasegVault;    /* the same (substate 7) */
    /* 0x328 */ struct ASEG *pasegVaultEnd; /* the same (substate 8) */
    /* 0x32C */ struct SM *psmZip;          /* the same (substate 9), played as an SM */
    /* 0x330 */ u8 blendB[0x100]; /* LoadAttach: BuildPlainBlend's second argument, with the quadword at 0x430 */
    union {
        /* 0x430 */ QW vecBlendB;
        /* 0x430 */ struct ASEG *apasegBlendB[4]; /* the same: SetAttachSubstate plays the first (substate 10) */
    };
    /* 0x440 */ u8 carry[0x30];   /* InitAttach: Carry_Init; StartAttach: Carry_SetState; LoadAttach: Carry_InitReach */
    /* 0x470 */ struct ASEG *pasegCarry; /* SetAttachSubstate (kinds 5 and 9): in the carry */
    u8 unknown_0x474[0x50];
    /* 0x4C4 */ LO *carryTarget;  /* StartAttach: the target of a kind 5 or 9 attach, handed to the carry */
    u8 unknown_0x4C8[0x28];
    /* 0x4F0 */ struct ASEG *pasegLadderUp;   /* SetAttachSubstate (kind 10, the stick pushed) */
    /* 0x4F4 */ struct ASEG *pasegLadderDown; /* the same (the stick at rest) */
    /* 0x4F8 */ struct ASEG *pasegSpecial;    /* the same (kind 11) */
    /* 0x4FC */ s32 field_0x4FC;  /* InitAttach sets -1 */
    /* 0x500 */ s32 noHold;       /* StartAttach: set for kinds 11 and 12 */
    u8 unknown_0x504[0x8];
    /* 0x50C */ struct ASEG *pasegPeek;     /* SetAttachSubstate (kind 12) */
    /* 0x510 */ struct ASEG *pasegHangIdle; /* the same (kind 13) */
    /* 0x514 */ struct ASEG *pasegPipeIdle; /* the same (kind 2) */
};

#if defined(__mips__)
SLY2_OFFSET_CHECK(ATTACH, field_0x260, 0x260);
SLY2_OFFSET_CHECK(ATTACH, field_0x2A0, 0x2A0);
SLY2_OFFSET_CHECK(ATTACH, runB, 0x240);
SLY2_OFFSET_CHECK(ATTACH, asegblA, 0x2F0);
SLY2_OFFSET_CHECK(ATTACH, blendB, 0x330);
SLY2_OFFSET_CHECK(ATTACH, carry, 0x440);
SLY2_OFFSET_CHECK(ATTACH, carryTarget, 0x4C4);
SLY2_OFFSET_CHECK(ATTACH, noHold, 0x500);
SLY2_OFFSET_CHECK(ATTACH, pasegPipeIdle, 0x514);
#endif

extern "C" void StartAttach(ATTACH *pattach, unsigned kind, LO *ptarget, s32 imember);
extern "C" void ForgetJtGuards(ATTACH *pattach);

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void ResetJtDynamicTunnel__FP2JT(ATTACH *pattach);
}
#endif

#endif
