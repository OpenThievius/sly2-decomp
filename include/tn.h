/* SPDX-License-Identifier: GPL-3.0-or-later */
/* TN, the tunnel: an LO subclass whose camera policy (CPTN, cplcy.h) follows a curve or steps through a list of camera steps. The
   fields are the ones the functions of src/tn/ and src/tn-rip/ read; SetTnTns is a method of the class (FP2TN), so one reader is
   enough for its fields. C and C++ (the C view has no vtable, the C++ one derives from LO). */
#ifndef SLY2_TN_H
#define SLY2_TN_H
#include "types.h"
#include "lm.h"

#define MAX_CAMERA_STEPS 4
#define TN_NO_OVERRIDE (-1) /* TN::tnsOverride: the focus's position decides the state */

/* a view of the tunnel: CPTN::ftnd holds the one the camera takes, TN::flags the bits of the ones the tunnel allows */
enum FTND {
    FTND_NONE = 0,
    FTND_FORWARD = 1,
    FTND_REVERSE = 2,
    FTND_FREE = 4
};

/* TN::ifollow and CPDEFI::cfk: what turns a free camera as the focus moves */
enum TNFOLLOW {
    TNFOLLOW_DEFAULT = -1, /* TN only: CPDEFI::cfk decides */
    TNFOLLOW_ACROSS = 0,   /* motion across the line of sight */
    TNFOLLOW_ALONG = 1     /* motion along it */
};

#ifdef __cplusplus
#include "lo.h"
struct TN : LO {
    u8 unknown_0x50[0x90];
#else
struct SO;
struct TN {
    u8 unknown_0x0[0x10];
    /* 0x10 */ struct SO *psoParent; /* LO::psoParent: CloneTn passes it to PloCloneLo */
    u8 unknown_0x14[0xCC];
#endif
    /* 0xE0 */ struct SO *psoFocus; /* the focus object the camera policy follows: SetTnTns passes it to SetCmPolicy; UpdateCameraZoneState sets it */
    /* 0xE4 */ u8 geom[0x18];       /* the collision geometry LoadCameraZone reads (ReadMeshFromStream); LoadCameraZone is the class's LoadFromBrx (slot 14) */
    /* 0xFC */ u8 bspc[0xC];        /* the BSP the same function reads next (ReadFaceTree, with the geometry) */
    /* 0x108 */ void *pcbsp;        /* the BSP's collision tree: UpdateCameraZoneState (the callback the tunnel registers) asks it for the polygon around the focus (PcgtPointInCbspQuick) */
    /* 0x10C */ struct CRV *pcrv;   /* the curve: CloneTn clones it, LoadCameraZone loads it, UpdateCameraZoneRailPosition measures on it */
    /* 0x110 */ s32 cstep;         /* the number of camera steps: LoadCameraZone sizes the world copy of the steps (tnfn.h, 0x90 bytes each) with it */
    /* 0x114 */ void *pstep;        /* the camera steps: LoadCameraZone reads the stack copy, then keeps the world copy */
    /* 0x118 */ void *pstepCurrent; /* the current camera step: SelectCameraZoneStep sets it, ClearCameraZoneStep clears it; LoadCameraZone points it at the world copy */
    /* 0x11C */ s32 fStepsFixed;    /* LoadCameraZone sets 1 once the steps live in the world heap */
    /* 0x120 */ s32 fCylinder;      /* UpdateCptn: the tunnel is a cylinder, its offset an angle and a radius; GetTnfnNose: cleared around ComputeCameraZoneRailCoordinates/CalculateTnPos, then restored */
    /* 0x124 */ s32 fAir;           /* UpdateCameraZoneState: when it is set the callback always applies the state */
    /* 0x128 */ s32 pri;            /* SetTnTns: the camera policy priority, 2 added */
    /* 0x12C */ s32 fFakeCylinder;  /* UpdateCameraZoneRailPosition (CPTN's update, slot 6): without a curve, the tunnel is a cylinder around posFake */
    /* 0x130 */ f32 dpanMax;        /* UpdateCptn: the most the angle on the cylinder changes in an update */
    /* 0x134 */ s32 tns;            /* SetTnTns: the state, TNS */
    /* 0x138 */ f32 tTns;           /* SetTnTns: the time of the last state change */
    /* 0x13C */ s32 tnsOverride;    /* UpdateTn tests it; UpdateCameraZoneState, SetCameraZoneForcedState, InitTn (-1) */
    /* 0x140 */ f32 sClosest;       /* UpdateCameraZoneRailPosition: the arc length (or angle times radius) of the point closest to the camera's nose */
    u8 unknown_0x144[0xC];
    /* 0x150 */ QW posFake;         /* UpdateCameraZoneRailPosition: the axis point of the fake cylinder */
    /* 0x160 */ f32 sRadFake;       /* UpdateCameraZoneRailPosition: the fake cylinder's radius, scales the angle into sClosest */
    /* 0x164 */ s32 flags;          /* InitTn (the constructor, slot 7) sets 7; LoadCameraZone clears bit 1 when there is no curve */
    /* 0x168 */ s32 fPullBack;      /* UpdateCptn */
    /* 0x16C */ s32 fPushIn;        /* UpdateCptn */
    /* 0x170 */ f32 dtPullBack;     /* UpdateCptn: how long the pull toward the view takes after the tunnel starts; InitTn sets 2.0 */
    /* 0x174 */ f32 gPullBack;      /* UpdateCptn: its strength; InitTn sets 1.0 */
    /* 0x178 */ f32 dtPushIn;       /* UpdateCptn: the same for the push after a cut or a manual turn; InitTn sets 2.0 */
    /* 0x17C */ f32 gPushIn;        /* UpdateCptn: its strength; InitTn sets 1.0 */
    /* 0x180 */ s32 ifollow;        /* UpdateCptn: what turns a free camera as the focus moves, -1 for the CPDEFI's; InitTn sets -1 */
    /* 0x184 */ s32 fCut;        /* ActivateFollowCameraController: the camera cuts to its first view */
    /* 0x188 */ f32 radFov;     /* the same: the field of view, 0 for the usual one */
    /* 0x18C */ s32 fNoSightCut; /* CheckFollowCameraTargetInSight: the camera never cuts for want of sight in this tunnel */
    /* 0x190 */ struct LO *paloLook; /* UpdateCptn: an object the free camera turns toward */
    u8 unknown_0x194[0xC];
    /* 0x1A0 */ QW clqLook;         /* a curve (CLQ) of the distance to paloLook: how fast the free camera takes the focus to move toward it (UpdateCptn) */
    /* 0x1B0 */ struct LM lmLook;   /* that speed's limits; InitTn sets both */
};

enum TNS {
    TNS_OFF = 0, /* SetTnTns revokes the camera policy */
    TNS_ON = 1   /* SetTnTns sets the camera policy */
};

#if defined(__mips__)
typedef char check_TN_psoFocus[((unsigned int)&((struct TN *)0)->psoFocus == 0xE0) ? 1 : -1];
typedef char check_TN_pcrv[((unsigned int)&((struct TN *)0)->pcrv == 0x10C) ? 1 : -1];
typedef char check_TN_pstepCurrent[((unsigned int)&((struct TN *)0)->pstepCurrent == 0x118) ? 1 : -1];
typedef char check_TN_pri[((unsigned int)&((struct TN *)0)->pri == 0x128) ? 1 : -1];
typedef char check_TN_tns[((unsigned int)&((struct TN *)0)->tns == 0x134) ? 1 : -1];
typedef char check_TN_tTns[((unsigned int)&((struct TN *)0)->tTns == 0x138) ? 1 : -1];
typedef char check_TN_tnsOverride[((unsigned int)&((struct TN *)0)->tnsOverride == 0x13C) ? 1 : -1];
#endif
#endif
