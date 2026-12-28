/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The types of src/pzo-hide/ (C and C++): the MEMBER block that the Attach* classes carry, and the three Attach* classes.
   MEMBER: a sub-object with its vtable pointer at 0x20 (Member_GetRandomPos, Member_GetPosNearJt read it; a vtable entry is
   delta, index, function). The Attach* classes hold it at +0xE0 (Cyl, Flat) or +0x190 (Crv), and their overrides of MEMBER's
   slots (AttachCrv_FGetWrapRange, AttachCyl_GetRandomPos) receive the whole object: the entry's delta is minus that offset.
   In C the vtable is a plain struct; in C++ the same bytes are virtuals, called as methods. */
#ifndef SLY2_PZO_HIDE_H
#define SLY2_PZO_HIDE_H
#include "types.h"
#include "dl.h"
#include "clock.h"
#include "bytes8.h"
#include "clq.h"
#include "lm.h"
#include "rsmg.h"
#ifdef __cplusplus
#include "sohit.h"
#endif

#ifdef __cplusplus
struct MEMBER {
    /* 0x0 */ s32 field_0x0;   /* reader: SetJtPipeState (a PIPE's word at 0x190, passed to SetJtOverrideTn) */
    u8 unknown_0x4[4];
    /* 0x8 */ f32 field_0x8;   /* InitCtrlBlock_182c70 (bevy_player_p6_182c70): FLT_MAX; a method of the class, so certain */
    /* 0xC */ s32 field_0xC;  /* reader: UpdateJtPipeLook (tests it for 0 before adding a safe point) */
    /* 0x10 */ s32 field_0x10; /* AttachPt_Init (1) and LiftPt_Init (-1) set it, after the base constructor */
    /* 0x14 */ s32 field_0x14; /* the same: -1 */
    u8 unknown_0x18[4];
    /* 0x1C */ s32 field_0x1C; /* the same: 7 */
    /* 0x20: the vtable pointer */
    virtual int FGetWrapRange(f32 *range); /* 1: Member_FGetWrapRange; AttachCrv_FGetWrapRange fills {min, max} and returns 1 */
    virtual void GetParam(void *joint, f32 *param); /* 2: Member_GetParam; Member_GetPosNearJt passes a joint and the result's address */
    virtual void GetPosFromParam(void *joint, void *position, f32 *heading, f32 param); /* 3: Member_GetPosFromParam */
    virtual void GetPosNearJt(void *joint, f32 *param, void *position, f32 *heading);   /* 4: Member_GetPosNearJt */
    virtual void Slot5();                  /* 5: Member_Slot20 (empty) */
    virtual void *Slot6();                 /* 6: Member_GetRandomPos reads the owner's LO from it */
};
#else
struct MEMBERVT {
    u8 unknown_0x0[0x30];
    /* 0x30 */ s16 delta;
    /* 0x32 */ s16 index;
    /* 0x34 */ void *(*fn)(void *);
};
struct MEMBER {
    u8 unknown_0x0[8];
    /* 0x8 */ f32 field_0x8;
    u8 unknown_0xC[4];
    /* 0x10 */ s32 field_0x10;
    /* 0x14 */ s32 field_0x14;
    u8 unknown_0x18[4];
    /* 0x1C */ s32 field_0x1C;
    /* 0x20 */ const struct MEMBERVT *vt;
};
#endif


/* a curve attachment: a CRV (InitCrv, CloneCrv, SMinCrv, SMaxCrv) with a MEMBER at +0x190 */
struct ATTACHCRV {
    u8 unknown_0x0[0x38];
    /* 0x38 */ f32 radius;          /* LO::radius: AttachCrv_PostLoad replaces the 1e10 InitLo left */
    u8 unknown_0x3C[0xE4 - 0x3C];
    /* 0xE4 */ s32 closed;        /* AttachCrv_FGetWrapRange (a wrap range only when closed? it returns 0 when 0), AttachCrv_GetParam */
    u8 unknown_0xE8[0x190 - 0xE8];
    /* 0x190 */ struct MEMBER member;
    /* 0x1B4 */ struct BYTES8 kept; /* AttachCrv_Clone */
    /* 0x1BC */ s32 field_0x1BC;  /* AttachCrv_Init sets 3 (a method of the class: one reader is enough) */
};

/* a cylinder attachment: an XFM (InitXfm, CloneXfm) with a MEMBER at +0xE0 */
struct ATTACHCYL {
    u8 unknown_0x0[0x38];
    /* 0x38 */ f32 radius;          /* AttachCyl_PostLoad, AttachCrv_PostLoad, AttachFlat_PostLoad (the three agree): 1e10 until PostLoad derives it */
    u8 unknown_0x3C[0xE0 - 0x3C];
    /* 0xE0 */ struct MEMBER member;
    /* 0x104 */ struct BYTES8 kept; /* AttachCyl_Clone */
    /* 0x10C */ f32 heightOffset;   /* the cylinder's radius: AttachCyl_GetParam and _GetPosFromParam convert between angles and arc lengths with it */
};

/* a flat attachment: an XFM with a MEMBER at +0xE0 */
struct ATTACHFLAT {
    u8 unknown_0x0[0x38];
    /* 0x38 */ f32 radius;          /* LO::radius: AttachFlat_PostLoad sets a fixed one in place of the 1e10 InitLo left */
    u8 unknown_0x3C[0xE0 - 0x3C];
    /* 0xE0 */ struct MEMBER member;
    /* 0x104 */ struct BYTES8 kept; /* AttachFlat_Clone */
    /* 0x10C */ s32 fNoReach;       /* AttachFlat_GetPosFromParam: the player's reach is not applied */
};

/* an attach point: an XFM with a MEMBER at +0xE0 (the constructor func_00183F08 is InitXfm, the member's, then three stores; AttachPt_OnAdd and
   AttachPt_OnRemove keep it in B_003E1414) */
struct ATTACHPT {
    u8 unknown_0x0[0x38];
    /* 0x38 */ f32 radius;          /* func_00183F50 (its PostLoad): 1e10 until then, as in ATTACHCYL */
    u8 unknown_0x3C[0xE0 - 0x3C];
    /* 0xE0 */ struct MEMBER member;
    u8 unknown_0x104[0x8];
    /* 0x10C */ void *ploGrab;     /* func_00184130: the object that grabbed the point */
    /* 0x110 */ f32 field_0x110;   /* the constructor sets 200.0 */
    /* 0x114 */ s32 jsg;           /* func_00184130 starts it for the grabber when nonzero */
    /* 0x118 */ s32 crsmg;         /* AttachPt_FAddRsmg (at most 4), func_00184130 */
    /* 0x11C */ struct RSMG arsmg[4];
    /* 0x15C */ s32 ctaskreq;      /* AttachPt_FAddTaskStateRequest (at most 4), func_00184130 */
    /* 0x160 */ u8 ataskreq[0x20]; /* the task state requests */
};

/* an object id and what PloFindSwObject finds for it (func_001842B0 fills three of them from their ids) */
struct OIDREF {
    s32 oid;
    void *plo;
};

/* a lift point, an ATTACHPT (its constructor func_00184268 calls the AttachPt one; LiftPt_OnGrab hands the grabber to StartMurrayLift) */
struct LIFTPT {
    struct ATTACHPT attachpt;
    /* 0x180 */ s32 field_0x180;   /* func_00184380 passes it to FSoDescendsFrom */
    /* 0x184 */ struct OIDREF aref[3]; /* func_00184268 clears the ids (-1), func_001842B0 resolves them */
    /* 0x19C */ s32 oidLast;       /* func_00184268 (-1), func_00184380 compares it with the other object's member.field_0x14 */
};

/* an attach zone: an XFM with a MEMBER at +0x130 (the constructor func_001843C0; AttachZone_OnAdd and AttachZone_OnRemove keep it in B_003E1438) */
struct ATTACHZONE {
    u8 unknown_0x0[0x38];
    /* 0x38 */ f32 radius;          /* LO::radius: func_001843F0 (the class's PostLoad) replaces the 1e10 InitLo left */
    u8 unknown_0x3C[0x110 - 0x3C];
    /* 0x110 */ QW field_0x110;    /* AttachZone_GetAimPos converts it to world space (a method of the class) */
    u8 unknown_0x120[0x10];
    /* 0x130 */ struct MEMBER member;
    u8 unknown_0x154[0x8];
    /* 0x15C */ void *field_0x15C; /* AttachZone_GetAimPos: the object whose world position it returns (a method of the class) */
};

/* One animation entry of a SOHIT subclass (0x10 bytes): SoHit_SetAnimEntry (func_0017F4C0) plays aseg and sm with flags; Chaser_SetStateAnim and
   Grab_SetStateAnim write oid and flags; ClearOidEntries (func_0017F3E0) sets oid to -1; ResolveOidEntries (func_0017F408) fills aseg and sm
   from the object found by oid */
struct ANIMENTRY {
    /* 0x0 */ s32 oid;
    /* 0x4 */ void *aseg;
    /* 0x8 */ void *sm;
    /* 0xC */ u32 flags;
};

/* RSMG, a rule state machine record: rsmg.h */

/* GRAB (class 75 by Grab_Init's role, guessed from state 1 handing an anchor to the player: decomp_names.md), a SOHIT (0x1C0 bytes,
   sohit.h): its fields from 0x1C0. In C (the C files of this module) SOHIT does not exist: the same fields follow 0x1C0 bytes of unknown. Readers: Grab_Reset (func_00181598),
   Grab_SetState (func_001815E8), Grab_FAddRsmg (func_001816E8), Grab_ReleasePlayer (func_00181728), Grab_Init, Grab_PostLoad (both methods). */
#define GRAB_FIELDS \
    s32 state;                  /* 0x1C0: Grab_SetState; the same slot holds Mount's and Chaser's state */ \
    f32 tState;                 /* 0x1C4: the clock at the last state change */ \
    struct MOUNT *pmount;       /* 0x1C8: Grab_SetState, Grab_ReleasePlayer: an object it passes to Mount_SetState (a MOUNT, whose field 0x294 it sets) */ \
    void *anchor;               /* 0x1CC: Grab_SetState stores it in the mount */ \
    struct ANIMENTRY aentry[3]; /* 0x1D0: Grab_Init, Grab_PostLoad (the methods that clear and resolve three entries) */ \
    s32 crsmg;                  /* 0x200: Grab_FAddRsmg's count (at most 4), Grab_Reset */ \
    struct RSMG arsmg[4];       /* 0x204: Grab_FAddRsmg passes the array and a maximum of 4 */

#ifdef __cplusplus
#include "clock.h"
#include "bytes8.h"
#include "mount.h"
#include "sw.h"

struct GRAB : SOHIT {
    GRAB_FIELDS
};

/* CHASER, a SOHIT (Chaser_SetState, Chaser_SetStateDistanceRanges, Chaser_SetStateAngleRanges, Chaser_FTakeHit are its methods). Per state
   (five) an animation entry at 0x220 and a range record at 0x270 whose two halves the two setters fill: the 8-byte pairs are passed by pointer
   and copied whole, their type is not known. */
struct CRV;
struct CHASERRANGE {
    s32 fDistance;          /* 0x0: Chaser_SetStateDistanceRanges sets it to 1 */
    s32 fAngle;             /* 0x4: Chaser_SetStateAngleRanges sets it to 1 */
    union { BYTES8 distanceMin; LM lmDistanceEnter; }; /* 0x8: Chaser_Update hands each pair to FCheckLm: a range the state is entered in */
    union { BYTES8 distanceMax; LM lmDistanceStay; };  /* 0x10: and one it is kept in */
    union { BYTES8 angleMin; LM lmAngleEnter; };       /* 0x18 */
    union { BYTES8 angleMax; LM lmAngleStay; };        /* 0x20 */
};

struct CHASER : SOHIT {
    /* 0x1C0 */ s32 state;   /* Chaser_SetState (-1 before the first); Chaser_FTakeHit */
    /* 0x1C4 */ f32 tState;  /* Chaser_SetState: the clock at the change */
    /* 0x1C8 */ s32 field_0x1C8; /* Chaser_Update: nonzero keeps radYaw as it is in states 1 and 2 */
    /* 0x1CC */ s32 field_0x1CC; /* Chaser_Update: nonzero stops the choice of a state from the ranges */
    /* 0x1D0 */ struct PATHZONE *ppathzone; /* Chaser_Update: FFindPathzoneCrv's pathzone */
    /* 0x1D4 */ struct SO *psoTarget; /* Chaser_Update: the object chased */
    /* 0x1D8 */ struct CRV *pcrv; /* Chaser_PostLoad: PcrvNew(0x2C9, 0x10) */
    /* 0x1DC */ f32 sCrv;    /* Chaser_Update: the place along pcrv */
    /* 0x1E0 */ QW posPath;  /* Chaser_Update: where the chaser was when pcrv was found */
    /* 0x1F0 */ QW posPathTarget; /* the same: where the target was */
    /* 0x200 */ f32 tPath;   /* the same: the clock */
    /* 0x204 */ f32 radYaw;  /* Chaser_AccelToward: the yaw LoadRotateMatrixRad turns into the heading it eases the rotation toward */
    u8 unknown_0x208[8];
    union {
        /* 0x210 */ s32 field_0x210[3]; /* Chaser_SetState clears these three words for states 0 to 2 and 4 (a vector, probably) */
        /* 0x210 */ QW vecVelocity;     /* Chaser_AccelToward: in state 3 the goal AddSoAcceleration scales toward (the same bytes as a vector) */
    };
    /* 0x220 */ ANIMENTRY aentry[5];  /* Chaser_SetState plays the entry of the new state; Chaser_SetStateAnim */
    /* 0x270 */ CHASERRANGE arange[5];
    /* 0x338 */ f32 field_0x338;    /* Chaser_Init sets 250.0 */
    u8 unknown_0x33C[0x4];
    /* 0x340 */ CLQ clqRemaining;   /* Chaser_Init sets g0 to 1.0; Chaser_Update: the speed factor from the length of path left */
    u8 unknown_0x34C[0x4];
    /* 0x350 */ CLQ clqTurn;        /* Chaser_Init sets g0 to 1.0; Chaser_Update: the speed factor from the angle to the path */
    u8 unknown_0x35C[0x4];
    /* 0x360 */ CLQ clqYaw;         /* Chaser_Init sets g1 to 1.0; Chaser_Update: radYaw from the angle to the target */
    u8 unknown_0x36C[0x4];
    /* 0x370 */ LM lmYaw;           /* Chaser_Init sets -FLT_MAX and FLT_MAX: the limits of radYaw */
    /* 0x378 */ u8 smp[0xC]; /* the smoother state Chaser_AccelToward hands AccelSoTowardMatSmooth */
    /* 0x384 */ f32 speedGain;     /* reader: Chaser_SetSpeedGain (func_001813F0), a method of the class, so certain */
};
SLY2_OFFSET_CHECK(CHASER, radYaw, 0x204);
SLY2_OFFSET_CHECK(CHASER, vecVelocity, 0x210);
SLY2_OFFSET_CHECK(CHASER, smp, 0x378);
SLY2_OFFSET_CHECK(CHASER, speedGain, 0x384);

/* SWARMRIDER::state */
enum SWARMRIDERSTATE {
    SWARMRIDERSTATE_Nil = -1,
    SWARMRIDERSTATE_Ride = 0,
    SWARMRIDERSTATE_Hit = 1,  /* knocked but alive: back to riding after a while */
    SWARMRIDERSTATE_Dead = 2,
};

/* a Swarm rider (0x70 bytes: Swarm_PostLoad allocates them; the swarm keeps them in its groups' lists and its dead list, linked through the DLE at 0x60) */
struct SWARMRIDER {
    /* 0x00 */ QW pos;                   /* Swarm_AbsorbTouch: the rider nearest the touching object, its position goes to the weapon record and the explosion */
    /* 0x10 */ QW tangent;               /* Swarm_Update: GetPathPosFromS fills it beside pos; Swarm_Render builds the rider's frame on it */
    /* 0x20 */ struct SWARMGROUP *group; /* Swarm_Reset, Swarm_SetRiderState; Swarm_PostLoad sets it on each rider it allocates */
    /* 0x24 */ s32 state;                /* SWARMRIDERSTATE: Swarm_SetRiderState; Swarm_PostLoad sets Nil, SwarmGroup_PlaceRiders does before its state call */
    /* 0x28 */ f32 tState;               /* the clock at the change */
    /* 0x2C */ f32 sSlotMin;             /* SwarmGroup_UpdateTargets: one end of the lerp that gives the rider's slot along the curve */
    /* 0x30 */ f32 sSlotMax;             /* the other end; SwarmGroup_LayoutBands writes the two together */
    /* 0x34 */ f32 sTargetMin;           /* the group target at which the lerp is at sSlotMin */
    /* 0x38 */ f32 sTargetMax;           /* the group target at which the lerp is at sSlotMax */
    /* 0x3C */ f32 s;                    /* reader: SwarmGroup_PlaceRiders (its place along the curve: the curve's length times (index + 0.5) over the alive count) */
    /* 0x40 */ f32 v;                    /* SwarmGroup_PlaceRiders clears it */
    /* 0x44 */ f32 sGoal;                /* SwarmGroup_UpdateTargets: the clamped slot */
    /* 0x48 */ f32 priority;             /* SwarmGroup_UpdateTargets: minus the distance of the slot's midpoint from the group target */
    /* 0x4C */ s32 hp;                   /* SwarmGroup_PlaceRiders copies the group's hpRider */
    /* 0x50 */ f32 offset;               /* Swarm_Update integrates it (a damped spring); Swarm_Render moves the rider sideways by it */
    /* 0x54 */ f32 roll;                 /* Swarm_Update reads it in the second spring; Swarm_Render rotates the rider by it */
    /* 0x58 */ f32 offsetVelocity;       /* Swarm_Update */
    /* 0x5C */ f32 rollVelocity;         /* Swarm_Update */
    /* 0x60 */ DLE dle;                  /* Swarm_Reset: the dead list's entry (InitDl's ibDle 0x60); SwarmGroup_PlaceRiders and _UpdateTargets walk it as the next rider */
    u8 unknown_0x68[0x8];
};

/* a group of riders (0x30 bytes). Readers that agree: Swarm_PostLoad (the oid, the curve it finds, the list), SwarmGroup_PlaceRiders,
   SwarmGroup_UpdateTargets and Swarm_AddGroup (which fills the first three words, hpRider and gap) */
struct SWARMGROUP {
    /* 0x0 */ s32 oid;    /* Swarm_AddGroup's first argument; Swarm_PostLoad finds the curve object by it */
    /* 0x4 */ s32 total;  /* Swarm_Reset: alive is reset to it; Swarm_PostLoad allocates that many riders (Swarm_AddGroup's second argument) */
    /* 0x8 */ s32 cBandMax; /* SwarmGroup_LayoutBands: at most this many riders make up the band; Swarm_AddGroup's third argument */
    /* 0xC */ s32 alive;  /* Swarm_Reset, Swarm_SetRiderState, SwarmGroup_PlaceRiders, SwarmGroup_UpdateTargets */
    /* 0x10 */ DL dl;     /* the group's live riders: Swarm_SetRiderState removes a dying one; Swarm_PostLoad inits it (InitDl 0x60) and appends; the head is the first rider */
    /* 0x1C */ s32 hpRider; /* SwarmGroup_PlaceRiders gives it to each rider; Swarm_AddGroup stores the constant at 0x2BE8AC */
    /* 0x20 */ f32 gap;   /* SwarmGroup_UpdateTargets (the rider spacing, at most the curve over twice the riders); Swarm_AddGroup stores its rate argument */
    /* 0x24 */ struct CRV *pcrv; /* Swarm_PostLoad stores the object it finds for the oid; SwarmGroup_PlaceRiders and _UpdateTargets pass it to SMaxCrv */
    /* 0x28 */ f32 target; /* SwarmGroup_UpdateTargets */
    /* 0x2C */ f32 timer;  /* Swarm_AddGroup sets -1 */
};

/* SWARM, a SOHIT: up to four groups, a dead list */
struct SWARM : SOHIT {
    /* 0x1C0 */ s32 active;            /* Swarm_Update does nothing while it is 0 */
    /* 0x1C4 */ LO *ploRender;         /* Swarm_Render draws it once per rider */
    /* 0x1C8 */ s32 cgroup;            /* Swarm_Reset */
    /* 0x1CC */ SWARMGROUP agroup[4];  /* Swarm_Reset (indexes it), Swarm_AbsorbTouch's Swarm_182AB8 agrees on 4 */
    /* 0x28C */ DL dlDead;             /* Swarm_Init: InitDl(&dlDead, 0x60); Swarm_Reset empties it; Swarm_SetRiderState appends */
};
#else
struct GRAB {
    u8 unknown_0x0[0x1C0];
    GRAB_FIELDS
};
#endif

/* the three lists of attachments by kind (OnAdd appends, OnRemove removes) */
extern struct DL g_sw_dlAttachCrv; /* ATTACHCRV */
extern struct DL g_sw_dlAttachCyl; /* ATTACHCYL */
extern struct DL g_sw_dlAttachFlat; /* ATTACHFLAT */
extern struct DL B_003E1414; /* ATTACHPT */
extern struct DL B_003E1438; /* ATTACHZONE */

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void SwarmGroup_LayoutBands(SWARM *, SWARMGROUP *group);
}
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
SWARMRIDER *Swarm_PriderNearest(SWARM *pswarm, QW pos);
void func_001815E8(struct GRAB *grab, s32 state);
}
#endif

#endif
