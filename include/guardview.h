/* SPDX-License-Identifier: GPL-3.0-or-later */
/* C views of STEP (step.h), STEPGUARD and ZONEGUARD (stepguard.h), which are C++ only: the part of each that the guard code written in C reads,
   with the same names and offsets. A C++ source uses STEP and STEPGUARD themselves. C only. */
#ifndef SLY2_GUARDVIEW_H
#define SLY2_GUARDVIEW_H
#ifdef __cplusplus
#error "guardview.h is the C view of stepguard.h: include stepguard.h in C++"
#endif
#include "types.h"
#include "guard.h"
#include "goals.h"

struct ASEGA;
struct JOY;
struct BASIC;
struct SO;

/* the C slice of STEP */
struct STEPVIEW {
    u8 unknown_0x0[0x10];
    /* 0x10 */ struct SO *psoParent;        /* LO::psoParent: LoadStepFromBrx converts a position out of its frame */
    u8 unknown_0x14[0x13C];
    /* 0x150 */ struct JOY *pjoy;           /* PO::pjoy: RotateStepToMat sets its stick angle */
    u8 unknown_0x154[0x54];
    /* 0x1A8 */ f32 radHeading;             /* STEP::radHeading: RotateStepToMat copies it into the controller */
    u8 unknown_0x1AC[0x4];
    /* 0x1B0 */ struct MATRIX3Q matHeading; /* SetGuardHeadingMat (GUARDHEADING's method) copies a rotation into it; STEP declares these bytes
                                               as unknown */
    u8 unknown_0x1E0[0x24];
    /* 0x204 */ s32 field_0x204;            /* STEP::field_0x204: func_00203FA0 sets it, GrfStepCustomXps tests it */
    /* 0x208 */ struct SO *psoSurface;      /* STEP::psoSurface: func_00203FA0 clears it when field_0x204 becomes set */
    u8 unknown_0x20C[0x24];
    /* 0x230 */ QW posWorld;                /* STEP::posWorld: TranslateStepToPos stores posLocal converted to world space */
    /* 0x240 */ QW posLocal;                /* STEP::posLocal: LoadStepFromBrx stores it, TranslateStepToPos reads it */
    u8 unknown_0x250[0x1C];
    /* 0x26C */ struct GOALSTACK goalstack; /* STEP::pgoalstack(): CloneStep gives the clone its own stack */
};

/* the C slice of STEPGUARD */
struct STEPGUARDVIEW {
    u8 unknown_0x0[0x26C];
    /* 0x26C */ struct GOALSTACK goalstack; /* STEP::pgoalstack() */
    u8 unknown_0x294[0x2C0 - 0x294];
    /* 0x2C0 */ u64 grfsgs;
    u8 unknown_0x2C8[0x338 - 0x2C8];
    /* 0x338 */ s32 field_0x338;
    /* 0x33C */ s32 field_0x33C;
    u8 unknown_0x340[0x34C - 0x340];
    /* 0x34C */ struct ASEGA *pasega;
    u8 unknown_0x350[0x364 - 0x350];
    /* 0x364 */ s32 field_0x364; /* STEPGUARD::field_0x364 (stepguard.h: GetGuardAlertOfJt); fun_001b9f80 clears it */
    u8 unknown_0x368[0x38C - 0x368];
    /* 0x38C */ struct BASIC *pbasicAlert;
    /* 0x390 */ s32 field_0x390;
    /* 0x394 */ s32 cgroup;
    u8 unknown_0x398[0x3A4 - 0x398];
    /* 0x3A4 */ s32 csensed;
    /* 0x3A8 */ s32 cignoredClass;
    u8 unknown_0x3AC[0x3C0 - 0x3AC];
    /* 0x3C0 */ s32 cclassFilter;
    u8 unknown_0x3C4[0x3CC - 0x3C4];
    /* 0x3CC */ struct ALERT *palert;
    u8 unknown_0x3D0[0x4A4 - 0x3D0];
    /* 0x4A4 */ s32 field_0x4A4; /* STEPGUARD::field_0x4A4 (stepguard.h: InitPatrolGuard); fun_001b9f80 sets 1 */
    u8 unknown_0x4A8[0x4C0 - 0x4A8];
    /* 0x4C0 */ s32 canim;
    u8 unknown_0x4C4[0xC];
    /* 0x4D0 */ struct GUARDANIM aanim[0x20];
    /* 0x8D0 */ struct ANIMREF aarefA[26];
    /* 0xA70 */ struct ANIMREF aarefB[26];
    /* 0xC10 */ struct ANIMREF aarefC[26];
    u8 unknown_0xDB0[0xE64 - 0xDB0];
    /* 0xE64 */ s32 sensing; /* STEPGUARD::sensing (stepguard.h: FIsGuardSensing); fun_001b9f80 clears it */
    u8 unknown_0xE68[0xF04 - 0xE68];
    /* 0xF04 */ f32 tCooldown;
    u8 unknown_0xF08[0xF3C - 0xF08];
    /* 0xF3C */ s32 fFlag;
    u8 unknown_0xF40[0xF64 - 0xF40];
    /* 0xF64 */ struct SENSOR *psensor;
    /* 0xF68 */ struct LO *ptargetGoto;
    u8 unknown_0xF6C[0x4];
    /* 0xF70 */ QW posGoto;
    u8 unknown_0xF80[0xF94 - 0xF80];
    /* 0xF94 */ s32 field_0xF94; /* STEPGUARD::cploCandidate (OnGuardRemove clears it); GoalBrain_FHasRefLists tests it */
    u8 unknown_0xF98[0xFA8 - 0xF98];
    /* 0xFA8 */ s32 field_0xFA8; /* STEPGUARD::cploBlocker (OnGuardRemove clears it); GoalBrain_FHasRefLists tests it */
    u8 unknown_0xFAC[0xFD0 - 0xFAC];
    /* 0xFD0 */ struct GUARDHEADING heading;
    u8 unknown_0xFE0[0x1010 - 0xFE0];
};

/* the C slice of ZONEGUARD (stepguard.h, class 60) */
struct ZONEGUARDVIEW {
    struct STEPGUARDVIEW guard;
    u8 unknown_0x1010[0x1070 - 0x1010];
    /* 0x1070 */ f32 curve[3];       /* ZONEGUARD::curve: InitZoneGuard (its init) sets it */
    u8 unknown_0x107C[0x4];
    /* 0x1080 */ f32 lowLimit;       /* ZONEGUARD::lowLimit */
    /* 0x1084 */ f32 highLimit;      /* ZONEGUARD::highLimit */
    /* 0x1088 */ f32 reach;          /* ZONEGUARD::reach */
    /* 0x108C */ struct LO *ploCommand; /* ZONEGUARD::ploCommand: GoalBrain_FHasZoneCommand tests it */
    u8 unknown_0x1090[0x10A0 - 0x1090];
};
#endif
