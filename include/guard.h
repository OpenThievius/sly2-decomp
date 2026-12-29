/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The objects a guard (STEPGUARD, stepguard.h) holds or points at, for C and C++: its animation references (ANIMREF, the table
   entries GUARDANIM, the jump block JUMPANIM and the JUMPER a jump animation drives), its heading controller GUARDHEADING, its
   home, damage and aim records, its SENSOR and the ALERT it shares with the guards that watch the same object.
   A field is listed with its readers (the field rule of lo.h); a C source gets the same layout as plain structs (SENSOR is a LO
   in C++, so in C its first 0x50 bytes are unknown). */
#ifndef SLY2_GUARD_H
#define SLY2_GUARD_H
#include "types.h"
#include "matrix3q.h"
#ifdef __cplusplus
#include "lo.h"
#endif

struct STEP;
struct STEPGUARD;
struct OXA;
struct XF;
struct LO;

/* An animation reference, 0x10 bytes: `kind` says what `pdata` points at (BindAnimref sets it: 0 a plain object, 1 an object kept
   as is, 2 a JUMPANIM block of 0x40 bytes from the slot heap, 3 a direction-animation set of 0xD0 bytes, -1 none); ResetAnimref
   frees the block of kinds 2 and 3. StartAnimref takes the same four words (kind, pv, pinst, n). */
struct ANIMREF {
    /* 0x0 */ s32 kind;    /* BindAnimref, ResetAnimref, CloneAnimref; func_00174EA0, GoalTrack_Activate, GoalHit_Activate test 2 */
    union {
        /* 0x4 */ void *pdata; /* ResetAnimref, UseGuardAnimation, UseGuardJumpAnimation; GoalAnimLeap_FHandleMessage passes it to PeaFindAsegLabel */
        /* 0x4 */ s32 oid;     /* before BindAnimref: the object id it hands to PloFindSwObject_thunk; ResetAnimref stores -1 here */
    };
    /* 0x8 */ void *pinst; /* the playing instance: GoalAnimLeap_FHandleMessage seeks it (SeekAsega); for kind 2 the JUMPER
                              (GoalHit_Activate, GoalTrack_Update and GoalTrack_Activate steer it) */
    /* 0xC */ u32 grf;     /* UseGuardAnimation stores its fourth argument, UseGuardJumpAnimation clears it; GoalAnimLeap_FHandleMessage
                              starts the animation again with grf | 1 (StartAnimref's flags) */
};

/* the 0x40-byte block of a kind-2 ANIMREF (from the slot heap) */
struct JUMPANIM {
    /* 0x0 */ s32 field_0x0;  /* InitJumpAnim sets -1, UseGuardJumpAnimation then stores its id */
    /* 0x4 */ void *pobject;  /* BindAnimref */
    /* 0x8 */ f32 tSeek1;     /* LoadJumpAnim: the time of the label 0x22, where the jump starts */
    /* 0xC */ f32 tSeek2;     /* SetJumperState (state 2) seeks the animation to it */
    /* 0x10 */ f32 tSeek3;    /* SetJumperState (state 3) */
    /* 0x14 */ f32 dtFlight;  /* SetJumperState (state 1): the flight time of an unguided jump, over the animation's speed */
    /* 0x18 */ f32 dtMin;     /* SetJumperState (state 1): the shortest flight time, over the speed; tLandStart is tLand minus it */
    /* 0x1C */ f32 distance;  /* GoalHit_Activate: the length of the jump it aims (only for kind 2, so the block is certain) */
    /* 0x20 */ QW vGravity;   /* SetJumperState (state 1): the gravity the launch solves with, scaled by the animation's speed squared */
    /* 0x30 */ s32 fLoaded;   /* LoadJumpAnim: it computes the block once */
    u8 unknown_0x34[0xC];
};

/* a jump in progress, the instance of a kind-2 ANIMREF: a BASIC (InitJumper sets its vtable at 0xC; HandleJumperMessage passes it to
   HandleLoMessage). Its methods: UpdateJumper (func_0020C0E8), SetJumperTarget, SetJumperState */
struct LOOKATGOAL; /* a look-at act (lookat.h): SetJumperTarget writes its target position */
#ifdef __cplusplus
struct JUMPER : BASIC {
#else
struct JUMPER {
    u8 unknown_0x0[0x10];
#endif
    /* 0x10 */ s32 state;           /* UpdateJumper switches on it; SetJumperTarget; func_00174EA0; FJumperDone tests 4 */
    /* 0x14 */ f32 tState;          /* UpdateJumper */
    u8 unknown_0x18[8];
    /* 0x20 */ QW vGravity;        /* SetJumperState keeps the actor's gravity here in state 0 and gives it back in state 4 */
    /* 0x30 */ struct JUMPANIM *pjumpanim; /* StartJumpAnim stores its first argument, the animation block it tested (certain: it also calls InitJumper and SetJumperState on this object) */
    /* 0x34 */ struct STEP *pso;    /* UpdateJumper: the jumping actor; StartJumpAnim stores it; SetJumperTarget and EndJumperFlight read its XF */
    /* 0x38 */ struct ASEGA *pasega; /* UpdateJumper; SetJumperState applies the animation to it and reads its rate */
    /* 0x3C */ s32 grfapl;          /* StartJumpAnim stores its third argument; SetJumperState hands it to ApplyAsegToHandle */
    /* 0x40 */ QW posTarget;        /* SetJumperTarget stores its position argument while the state is 0 */
    /* 0x50 */ f32 tLand;           /* UpdateJumper */
    /* 0x54 */ f32 tLandStart;      /* UpdateJumper */
    /* 0x58 */ struct LO *ploTarget; /* GoalJump_Activate copies its goal's target */
    /* 0x5C */ s32 fFacing;         /* GoalJump_Activate copies its goal's fFacing */
    /* 0x60 */ s32 fTrackTarget;    /* SetJumperTarget follows the target in flight while it is set, UpdateJumper tests it, GoalTrack_Activate sets it; EndJumperFlight clears it */
    /* 0x64 */ s32 fFar;           /* SetJumperState (state 1) picks the wider guided-launch limits while it is set */
    /* 0x68 */ struct LOOKATGOAL *plookat; /* SetJumperTarget moves its position; EndJumperFlight frees it (ReleaseAct takes its address) */
    u8 unknown_0x6C[0x4];
};
#ifdef __cplusplus
SLY2_OFFSET_CHECK(JUMPER, vGravity, 0x20);
SLY2_OFFSET_CHECK(JUMPER, grfapl, 0x3C);
SLY2_OFFSET_CHECK(JUMPER, fFar, 0x64);
SLY2_OFFSET_CHECK(JUMPANIM, vGravity, 0x20);
#endif

/* one entry of a guard's animation table (0x20 bytes): an ANIMREF and the sgs group it plays for */
struct GUARDANIM {
    /* 0x0 */ struct ANIMREF ref;
    /* 0x10 */ u64 grf; /* PguardanimEnsure (its key), PguardanimBestMatch */
    u8 unknown_0x18[0x8];
};

/* MATRIX3Q: matrix3q.h */

/* a guard's heading controller, 0x10 bytes embedded at STEPGUARD 0xFD0. While fHold is 0 it applies the guard's heading to its
   STEP (SetGuardHeadingRad sets the target radian, SetGuardHeadingMat copies a rotation matrix in) */
struct GUARDHEADING {
    /* 0x0 */ void *field_0x0;    /* GrfGuardCustomXps (85) reads it */
    /* 0x4 */ s32 fHold;          /* HoldGuardHeading sets 1, ReleaseGuardHeading clears it; SetGuardHeadingRad and SetGuardHeadingMat act only at 0 */
    /* 0x8 */ s32 field_0x8;      /* InitGuardHeading clears it (with the two words before it) */
    /* 0xC */ struct STEP *pstep; /* SetGuardHeadingStep and SetGuardHeadingStepClone set it (CloneGuard passes the guard); SetGuardHeadingRad, SetGuardHeadingMat */
};

/* a guard's home record (OnGuardAdd fills it from the guard's start position and heading) */
struct HOME {
    u8 unknown_0x0[0x8];
    /* 0x8 */ void *pposHome; /* OnGuardAdd */
    /* 0xC */ f32 yaw;        /* OnGuardAdd */
};

/* a guard's fall check, 0x10 bytes (STEPGUARD::pfallcheck; PostGuardLoad allocates it): UpdateFallCheck, FGuardOffGround and SetFallCheckState agree on the fields */
struct FALLCHECK {
    /* 0x0 */ struct STEPGUARD *pguard; /* the guard: FGuardOffGround reads its surface, mode and sgs; UpdateFallCheck calls its FInvulnerable (slot 76) */
    /* 0x4 */ s32 state;                /* UpdateFallCheck switches on it (0 on ground, 1 off ground, 2 falling), SetFallCheckState */
    /* 0x8 */ f32 tState;               /* the clock time of the last state change: UpdateFallCheck compares the clock with it */
    /* 0xC */ s32 fEnabled;             /* UpdateFallCheck returns while it is 0 */
};

/* a guard's aim object (STEPGUARD::paimstate): a LO that plays an animation at a target for the guard. Its methods: the init
   InitGuardAim (slot 7), PostGuardAimLoad (15), CloneGuardAim (41). UpdateGuard waits for its animation reference to finish. */
#ifdef __cplusplus
struct AIMSTATE : LO {
#else
struct AIMSTATE {
    u8 unknown_0x0[0x50];
#endif
    /* 0x50 */ s32 field_0x50;   /* InitGuardAim sets 0 */
    /* 0x54 */ f32 field_0x54;   /* InitGuardAim sets 300 */
    /* 0x58 */ f32 field_0x58;   /* InitGuardAim sets -5000 */
    /* 0x5C */ f32 field_0x5C;   /* InitGuardAim sets 5000 */
    /* 0x60 */ f32 field_0x60;   /* InitGuardAim sets 0.2 */
    /* 0x64 */ f32 field_0x64;   /* InitGuardAim sets 0.5 */
    /* 0x68 */ f32 radLimit;     /* InitGuardAim sets 0.17453295, ten degrees in radians */
    /* 0x6C */ f32 field_0x6C;   /* InitGuardAim sets a rodata float */
    u8 unknown_0x70[0xC];
    /* 0x7C */ s32 oidA;         /* SetGuardAimOids stores its first id, InitGuardAim sets -1, PostGuardAimLoad resolves it (a transform of the guard) */
    /* 0x80 */ s32 oidB;         /* SetGuardAimOids' second id (a second transform of the guard) */
    /* 0x84 */ s32 oidLabel;     /* SetGuardAimOids' third id: PostGuardAimLoad looks it up as a label of the animation (PeaFindAsegLabel) */
    u8 unknown_0x88[0x8];
    /* 0x90 */ QW vecRest;       /* PostGuardAimLoad: the rest vector PredictAsegEffect computes */
    /* 0xA0 */ struct XF *pxfA;       /* PostGuardAimLoad: the guard's transform for oidA */
    /* 0xA4 */ struct XF *pxfB;       /* PostGuardAimLoad: the guard's transform for oidB */
    /* 0xA8 */ s32 field_0xA8;   /* InitGuardAim sets 1 */
    /* 0xAC */ struct STEPGUARD *pguard; /* PostGuardAimLoad: the nearest ancestor of class 0x38; the init, SetGuardAimAnim, SetGuardAimAnimBind, SetGuardAimJumpAnim and SetGuardAimJumpAnimBind pass it to ResetAnimref and BindAnimref as the owner */
    /* 0xB0 */ struct ANIMREF animref; /* ResetAnimref, BindAnimref, CloneAnimref take its address */
    /* 0xC0 */ struct ANIMREF *panimref; /* UpdateGuard; PostGuardAimLoad points it at animref unless the id is 0x2CC; ResetDirAnimSet clears it */
};

/* the object that damages a guard (an SO subclass, stepguard.h's SRC_DAMAGE in C++) */
struct SRC_DAMAGE;

/* a guard's damage watch, 0x14 bytes (STEPGUARD::pdamage; PostGuardLoad allocates it): InitGuardDamage (its constructor), ResetGuardDamage,
   UpdateGuardDamage, SetGuardDamageState and SetGuardDamageSource agree on the fields */
struct GUARDDAMAGE {
    /* 0x0 */ struct STEPGUARD *pguard; /* InitGuardDamage sets it; UpdateGuardDamage calls its FInvulnerable and GetVelocityVec, SetGuardDamageState
                                           hands it to the absorb work item */
    /* 0x4 */ s32 state;               /* InitGuardDamage and ResetGuardDamage set -1; UpdateGuardDamage switches on it (0 watching, 1 hit, 2 damaging) */
    /* 0x8 */ f32 tState;              /* SetGuardDamageState: the clock time of the last change; UpdateGuardDamage compares the clock with it */
    /* 0xC */ struct SRC_DAMAGE *psrc; /* the source of the last hit: SetGuardDamageSource (0x20D460) stores it, HandleStepguardMessage compares it
                                          (message 5), UpdateGuardDamage and SetGuardDamageState read it */
    /* 0x10 */ s32 fActive;            /* InitGuardDamage and ResetGuardDamage set 1; UpdateGuardDamage returns while it is 0 */
};

/* one object a SENSOR watches (0x10 bytes): AddSensorLo, RemoveSensorLo, ResetSensorStates, SetSensorEntryState, PentryFindSensorLo */
struct SENSORENTRY {
    /* 0x0 */ struct LO *plo;   /* AddSensorLo stores the watched object, PentryFindSensorLo looks it up */
    /* 0x4 */ s32 state;        /* SetSensorEntryState (and its event), ResetSensorStates clears it */
    /* 0x8 */ f32 tState;       /* SetSensorEntryState and ResetSensorStates set it to the clock */
    /* 0xC */ f32 tFirst;       /* SetSensorEntryState sets it on the first state change (state 0 to another) */
};

/* SENSOR, the sensor object a guard owns (STEPGUARD::psensor): a LO subclass (its vtable is at 0xC and CloneGuard calls its slot
   41), size not known. It watches up to 8 objects and keeps a state for each (AddSensorLo, RemoveSensorLo, ResetSensorStates,
   SetSensorEntryState, PentryFindSensorLo, UpdateSensorEntries). OnGuardAdd (26) sets powner and poxa, ClearGuardSensing clears the count;
   SetGuardSensorVolume/48/70 are its setters and getter of 0xE8 and 0xEC; FCanGuardSenseStimulus (89) reads the volume at 0xE8. */
#ifdef __cplusplus
struct SENSOR : LO {
    u8 unknown_0x50[0x90];
#else
struct SENSOR {
    u8 unknown_0x0[0xE0];
#endif
    /* 0xE0 */ void *powner;     /* OnGuardAdd (26): the guard */
    /* 0xE4 */ struct OXA *poxa; /* OnGuardAdd (26): the guard's poxa */
    /* 0xE8 */ void *pvolume;    /* SetGuardSensorVolume sets it; FCanGuardSenseStimulus tests its grfo bit 60 and hands it to FVolumeContainsPoint */
    /* 0xEC */ s32 field_0xEC;   /* func_00259D48 sets it, func_00259D70 returns it */
    /* 0xF0 */ s32 fForce;       /* NNextSensorState: it senses the object at once; OnGuardRemove clears both */
    /* 0xF4 */ s32 fSuppress;    /* NNextSensorState: it senses nothing */
    /* 0xF8 */ s32 grfSensing;   /* readers: ForgetJtGuards (bit 0 tested), fun_001B9F80 sets 3 (it declares its own SENSOR view), asm-archive 1541D8 tests bits 0, 1 and 3 */
    /* 0xFC */ s32 centry;       /* the objects watched: ClearGuardSensing clears it; AddSensorLo (bounded by 8), RemoveSensorLo,
                                    ResetSensorStates, PentryFindSensorLo, UpdateSensorEntries */
    /* 0x100 */ struct SENSORENTRY aentry[8]; /* the same functions */
};

/* ALERT, the shared alarm of the guards that watch one object: 0xAC bytes (PalertEnsure allocates it), kept in the list at
   g_sw_dlAlert by InitAlert. AddAlertGuard stores a guard in apguard[] and counts it, RemoveAlertGuard takes it out. */
struct ALERT {
    /* 0x0 */ f32 tStart;       /* AddAlertGuard stores the game time when the first guard joins */
    /* 0x4 */ f32 tState;       /* SetAlertState: the time of the last state change */
    /* 0x8 */ s32 field_0x8;    /* InitAlert: -1; SetAlertState stores the state */
    /* 0xC */ struct LO *palo;  /* InitAlert: its second argument, the object PalertFind searches for; GoalAlertStand_Update and GoalAlertStand_SetState read it */
    /* 0x10 */ s32 field_0x10;  /* InitAlert: -1 */
    /* 0x14 */ f32 field_0x14;  /* InitAlert: 1.0 */
    /* 0x18 */ f32 radCone;     /* InitAlert: 2.0; GoalAlertStand_Update compares an angle with it */
    /* 0x1C */ s32 field_0x1C;  /* func_0020A818: while it is set no guard answers the alert */
    /* 0x20 */ struct ALERT *next; /* PalertFind walks SW::dlAlert by it */
    u8 unknown_0x24[0x4];
    /* 0x28 */ s32 cguard;      /* AddAlertGuard, RemoveAlertGuard */
    /* 0x2C */ struct STEPGUARD *apguard[8]; /* AddAlertGuard, RemoveAlertGuard */
    u8 unknown_0x4C[0x60];
};

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
float GetAlertPan(ALERT *palert);
void SetFallCheckState(FALLCHECK *self, int state);
QW PosSensorOrigin(SENSOR *sensor);
}
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
struct GEOM;

extern "C" {
void EnableFallCheck(FALLCHECK *pfallcheck);
int FDoneAnimref(ANIMREF *ref);
int FFilterSensorBasic(SENSOR* psensor, GEOM* pgeom);
void ResetSensorStates(SENSOR *sensor);
void StopAnimref(ANIMREF *ref);
}
#endif

#endif
