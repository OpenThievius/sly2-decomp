/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The goals of a guard and of the player's partners: the subclasses of GOAL (include/goal.h, class 155, 0x30 bytes) that a goal
   stack holds (a guard's, or a JT's: GoalFollowCrvVjoy and the partner goals at the end), and the records they share (GOALSTACK, GOALTARGET, ROUTE, the brain's GOALCMD). One definition for C and C++: in C++ each class derives
   from its parent (GOAL, or GOALANIM, GOALHIT, GOALFOLLOWCRV); in C (goal.h is C++ only) the same layout is written flat, the
   parents' fields repeated through their *_FIELDS macros after GOAL_FIELDS, GOAL's 0x30 bytes.

   Each class is identified by its class id in retail's class table (0x2BAAE8, config/recovered/class_diff.tsv): the id is what
   PushStepGoal and GoalStack_PgoalFind take, and the class's vtable names its methods (slot 7 Init, 8 Activate, 9 Deactivate,
   10 Update, 13 FHandleMessage). The table also gives the parent and the size. Class names follow the recovered names of the
   methods (config/recovered/decomp_names.md) where there are some, else the class id. A field is listed with its readers: a
   method of the class (certain), or two functions that agree, or a function that gets the goal by class id (certain). */
#ifndef SLY2_GOALS_H
#define SLY2_GOALS_H
#include "types.h"
#include "guard.h"
#include "goalstack.h"
#include "goaltarget.h"
#ifdef __cplusplus
#include "goal.h"
#endif

struct LO;
struct SO;
struct XF;
struct STEP;
struct STEPGUARD;
struct CRV;
struct PIPE;
struct PZLINK;
struct PATHZONE;
struct JOY;

/* The actor of a guard's goal: every goal here belongs to a STEPGUARD */
#define GOAL_GUARD(goal) ((struct STEPGUARD *)(goal)->pstep)
/* The actor of a player's goal (GoalFollowCrvVjoy, the partner goals): a JT (jt.h; in C its view JTVIEW, jtview.h) */
#ifdef __cplusplus
#define GOAL_JT(goal) ((struct JT *)(goal)->pstep)
#else
#define GOAL_JT(goal) ((struct JTVIEW *)(goal)->pstep)
#endif

/* The goal stack, embedded in STEP at 0x26C (STEP::goalstack): GOALSTACK, include/goalstack.h */

/* GOALTARGET, a place a goal goes to or stands at (SetGoalTarget hands one to a goal): goaltarget.h */

/* The route a GoalFollowRoute walks: SetState (kind, waypoints), NextWaypoint (the count) */
struct ROUTE {
    u8 unknown_0x0[0x50];
    /* 0x50 */ s32 cwaypoint;              /* NextWaypoint: the goal ends when its index reaches it */
    u8 unknown_0x54[0xC];
    /* 0x60 */ struct GOALTARGET awaypoint[6]; /* GoalFollowRoute_SetState indexes it by the goal's index; 6 is only the room up to kind */
    /* 0x120 */ s32 kind;                  /* GoalFollowRoute_SetState: 0 walks a two-point curve, 1 goes to the waypoint */
    u8 unknown_0x124[0x4];
    /* 0x128 */ struct PATHZONE *ppathzone; /* reader: GoalFollowRoute_Update (GoalFollowRoute's Update): the walk ends when the guard's zone is this one */
};

/* a quadword read whole or by lanes */
union VECTORQW { QW q; f32 f[4]; };

/* A command of the brain (0x70 bytes): GoalBrain_SetCommand switches on its type and copies its arguments to the goal it starts */
struct GOALCMDARGS {
    /* 0x0 */ void *arg;            /* the command's object, of a type each command picks: an LO (GoalBrain_SetCommand's
                                       ptarget commands, GetGuardAlertOfJt), an SO (command 0xB1's psoHeld), a GOAL (SetSearchGoal),
                                       a HITFX (GoalBrain_Update, command 2) or a script (command 5, SetGuardScript) */
    /* 0x4 */ f32 argf;             /* command 18 */
    u8 unknown_0x8[0x4];
    /* 0xC */ u32 grfHit;           /* as GOALHIT::args: GoalHit_Activate tests 0x40000, GoalHitA1_Activate picks the animation from it */
    u8 unknown_0x10[0x20];
    /* 0x30 */ union VECTORQW vecVelocity; /* as GOALHIT::args: GoalHit_Activate (its xy heading and length) */
    u8 unknown_0x40[0x20];
} __attribute__((aligned(16)));    /* the 0x60 bytes are copied whole to the goal of commands 9, 10 and 11 */

/* GOALCMD::type, named after the goal GoalBrain_SetCommand starts for it */
enum GOALCMDK {
    GOALCMDK_Nil = -1,      /* GoalBrain_Init */
    GOALCMDK_Start = 0,     /* GoalBrain_Activate; GoalBrain_Update turns it into GOALCMDK_Idle */
    GOALCMDK_Idle = 1,
    GOALCMDK_Search = 2,
    GOALCMDK_Anim = 3,
    GOALCMDK_Notice = 4,
    GOALCMDK_Script = 5,
    GOALCMDK_B0 = 6, /* a hex name is the class id of a goal whose role is unknown */
    GOALCMDK_Grab = 7,
    GOALCMDK_Flinch = 8,
    GOALCMDK_HitA1 = 9,
    GOALCMDK_HitA2 = 10,
    GOALCMDK_HitA3 = 11,
    GOALCMDK_B2 = 12,
    GOALCMDK_AnimB4 = 13,
    GOALCMDK_AnimB6 = 14,
    GOALCMDK_AnimAE = 15,
    GOALCMDK_GotoTarget = 16,
    GOALCMDK_Anim9E = 17,
    GOALCMDK_Flee = 18,
    GOALCMDK_SnapToPoint = 19
};

/* the class ids of the goals PushStepGoal and FindStepGoal take */
enum GOALCID {
    GOALCID_Brain = 0x9C,
    GOALCID_Anim = 0x9D,
    GOALCID_Anim9E = 0x9E,
    GOALCID_Track = 0x9F,
    GOALCID_Hit = 0xA0,
    GOALCID_HitA1 = 0xA1,
    GOALCID_HitA2 = 0xA2,
    GOALCID_HitA3 = 0xA3,
    GOALCID_React = 0xA4,
    GOALCID_Notice = 0xA5,
    GOALCID_FollowCrvAnim = 0xA7,
    GOALCID_FollowCrvVjoy = 0xA8,
    GOALCID_Script = 0xA9,
    GOALCID_Idle = 0xAA,
    GOALCID_Search = 0xAB,
    GOALCID_Jump = 0xAC,
    GOALCID_Stand = 0xAD,
    GOALCID_AnimAE = 0xAE,
    GOALCID_Flinch = 0xAF,
    GOALCID_B0 = 0xB0,
    GOALCID_Grab = 0xB1,
    GOALCID_B2 = 0xB2,
    GOALCID_B3 = 0xB3,
    GOALCID_AnimB4 = 0xB4,
    GOALCID_AnimB6 = 0xB6,
    GOALCID_GotoTarget = 0xB7,
    GOALCID_Goto = 0xBA,
    GOALCID_Flee = 0xBD,
    GOALCID_SnapToPoint = 0xBF,
    GOALCID_PartnerFollow = 0xC2,
    GOALCID_PartnerAttackMurray = 0xC3,
    GOALCID_PartnerAttackBentley = 0xC4,
    GOALCID_PartnerAttackSly = 0xC5
};

struct GOALCMD {
    /* 0x0 */ s32 type;             /* GOALCMDK: GoalBrain_SetCommand switches on it, GoalBrain_Update; SetGuardIdleVariant */
    u8 unknown_0x4[0xC];
    /* 0x10 */ struct GOALCMDARGS args;
} __attribute__((aligned(16)));

#ifdef __cplusplus
#define GOAL_FIELDS
#else
/* C: GOAL's 0x30 bytes (include/goal.h). pstep is GOAL's STEP; a guard goal's actor is a STEPGUARD, so C names it that. */
#define GOAL_FIELDS \
    u8 unknown_0x0[0x10]; \
    /* 0x10 */ struct STEPGUARD *pstep; \
    u8 unknown_0x14[0x4]; \
    /* 0x18 */ struct GOAL *pgoalChild; \
    u8 unknown_0x1C[0x14];
struct GOAL { GOAL_FIELDS };
#endif

/* Each class: its fields as a macro (for the C flat form and the C forms of its subclasses), then the class. */
#ifdef __cplusplus
#define GOAL_CLASS(name, base, fields) struct name : base { fields };
#else
#define GOAL_CLASS(name, base, fields) struct name { base##_C fields };
#define GOAL_C GOAL_FIELDS
#endif

/* 0x9C (156) GoalBrain, 0xB0 bytes: GoalBrain_Init, GoalBrain_Activate, GoalBrain_Update, GoalBrain_SetCommand (GoalBrain_*). The goal
   it runs sits in pgoalChild. */
#define GOALBRAIN_FIELDS \
    /* 0x30 */ struct GOALCMD cmd;  /* the current command: GoalBrain_SetCommand, GoalBrain_Update; SetGuardIdleVariant reads its type */ \
    /* 0xA0 */ f32 tCommand;        /* GoalBrain_SetCommand: when it was set */ \
    /* 0xA4 */ f32 tRetry;          /* GoalBrain_SetCommand (command 17), GoalBrain_Update */
GOAL_CLASS(GOALBRAIN, GOAL, GOALBRAIN_FIELDS)

/* 0x9D (157) GoalAnim, 0x50 bytes: Init GoalAnim_Init, Activate GoalAnim_Activate, Deactivate GoalAnim_Deactivate, GoalAnim_Update,
   GoalAnim_FHandleMessage, GoalAnim_SetState, FGoalAnimDone. The parent of the animation goals below. */
#define GOALANIM_FIELDS \
    /* 0x30 */ s32 state;           /* GoalAnim_SetState; FGoalAnimDone (state 1) */ \
    /* 0x34 */ f32 tState;          /* GoalAnim_SetState */ \
    /* 0x38 */ struct LO *ptarget;  /* what it looks at: GoalTrack_Update reads its position, GoalAnim9E_Deactivate tests it; the brain's commands
                                       3, 13, 14, 17 and GoalReact, GoalStand, GoalFollowCrvAnim, GoalFlee set it */ \
    /* 0x3C */ s32 sgs;             /* GoalAnim_Activate adds it to the guard's sgs, GoalAnim_Deactivate removes it; each Init sets its own */ \
    /* 0x40 */ struct ANIMREF *panimref; /* GoalAnim_Activate takes PguardanimCurrent's entry when it is 0; GoalHitA1_Activate points it into
                                            the guard's aarefB; GoalAnim_Update */ \
    u8 unknown_0x44[0xC];
GOAL_CLASS(GOALANIM, GOAL, GOALANIM_FIELDS)
#ifndef __cplusplus
#define GOALANIM_C GOAL_FIELDS GOALANIM_FIELDS
#endif

/* 0x9F (159) a GoalAnim that steers its jump animation's JUMPER at the target, 0x60 bytes: Init GoalTrack_Init, Activate GoalTrack_Activate,
   Update GoalTrack_Update, Deactivate GoalTrack_Deactivate, FHandleMessage GoalTrack_FHandleMessage; func_00174EA0 (slot 12 of GoalAnim) reads its jumper */
#define GOALTRACK_FIELDS \
    /* 0x50 */ s32 fTrackTarget;    /* GoalTrack_Update clears it without a jumper, GoalTrack_Activate sets it for a kind-2 animref */ \
    u8 unknown_0x54[0xC];
GOAL_CLASS(GOALTRACK, GOALANIM, GOALTRACK_FIELDS)

/* 0xA0 (160) GoalHit, 0xC0 bytes: GoalHit_Activate, GoalHit_Deactivate, GoalHit_Update; 0xA1, 0xA2, 0xA3 derive from it (Init
   GoalHitA1_Init, GoalHitA2_Init, GoalKnockDown_Init; the brain's commands 9, 10 and 11 copy their arguments into args) */
#define GOALHIT_FIELDS \
    /* 0x50 */ struct GOALCMDARGS args; /* the command's arguments: arg is the object that hit (GoalHit_Activate, GoalHitA1_Activate; GetGuardAlertOfJt
                                           reads it as the object 0xA1 and 0xA2 hold), grfHit, vecVelocity */ \
    /* 0xB0 */ f32 tJolt;           /* GoalHit_Activate sets it 0.05 after a rumble; GoalHit_Update jolts the camera when it passes */ \
    /* 0xB4 */ f32 tLimit;          /* GoalHit_Activate; GoalHit_Update calls SetSoImpactKind when it passes */ \
    u8 unknown_0xB8[0x8];
GOAL_CLASS(GOALHIT, GOALANIM, GOALHIT_FIELDS)

/* 0xA4 (164) GoalReact, 0x50 bytes: Init GoalReact_Init, Activate GoalReact_Activate, Deactivate GoalReact_Deactivate, Update GoalReact_Update,
   FHandleMessage GoalReact_FHandleMessage, SetState GoalReact_SetState, FGoalReactDone */
#define GOALREACT_FIELDS \
    /* 0x30 */ struct LO *ptarget;  /* GoalReact_SetState subscribes to it; GoalReact_FHandleMessage compares the message's object with it */ \
    /* 0x34 */ s32 state;           /* GoalReact_SetState, FGoalReactDone */ \
    /* 0x38 */ f32 tState;          /* GoalReact_SetState */ \
    /* 0x3C */ struct XF *pxf;      /* GoalReact_SetState: the aim transform it hands to SetGuardAim (it tests its pxfParent) */ \
    /* 0x40 */ s32 fHit;            /* GoalReact_FHandleMessage sets it on message 0xB from the guard */ \
    u8 unknown_0x44[0xC];
GOAL_CLASS(GOALREACT, GOAL, GOALREACT_FIELDS)

/* The range a notice waits in (GoalNotice_SetState): its cooldown is drawn from [lo, hi] (GRandInRange). */
struct GOALREACTRANGE {
    u8 unknown_0x0[0x60];
    /* 0x60 */ f32 lo;
    /* 0x64 */ f32 hi;
};

/* 0xA5 (165) GoalNotice, 0x60 bytes: Init GoalNotice_Init, Activate GoalNotice_Activate, Deactivate GoalNotice_Deactivate, GoalNotice_Update,
   GoalNotice_SetState, FGoalNoticeDone. The brain's command 4 and GoalPicked start it (turn to an object). */
#define GOALNOTICE_FIELDS \
    /* 0x30 */ struct LO *ptarget;  /* GoalNotice_Activate hands it to SetGuardAlertObject (the guard's alert object); GoalBrain_SetCommand,
                                       GoalB2_SetState set it */ \
    /* 0x34 */ s32 state;           /* GoalNotice_SetState, FGoalNoticeDone */ \
    /* 0x38 */ f32 tState;          /* GoalNotice_SetState (a method of the class): the clock at the last change */ \
    /* 0x3C */ struct GOALREACTRANGE *prange; /* GoalNotice_SetState: set in state 1 from the brain's data, cleared on leaving it; it hands it to GoalReact */ \
    /* 0x40 */ s32 field_0x40;      /* GoalB2_SetState sets 1 */ \
    /* 0x44 */ struct PATHZONE *pzone; /* GoalNotice_SetState (state 3): PpathzoneFindPos of where the target was */ \
    u8 unknown_0x48[0x8]; \
    /* 0x50 */ QW posLast;          /* GoalNotice_SetState (state 3): where the target was seen */
GOAL_CLASS(GOALNOTICE, GOAL, GOALNOTICE_FIELDS)

/* 0xA6 (166) GoalFollowCrv, 0xC0 bytes: GoalFollowCrv_Init, _Activate, _Update, _SetState (slot 15), _SetCrv, _FBlocked; 0xA7 and
   0xA8 derive from it */
#define GOALFOLLOWCRV_FIELDS \
    /* 0x30 */ struct CRV *pcrv;    /* GoalFollowCrv_SetCrv */ \
    /* 0x34 */ f32 s;               /* the position on the curve: GoalFollowCrv_SetCrv */ \
    /* 0x38 */ s32 reverse;         /* GoalFollowCrv_SetCrv */ \
    /* 0x3C */ s32 open;            /* GoalFollowCrv_SetCrv: 1 when the curve is not closed */ \
    /* 0x40 */ s32 field_0x40;      /* GoalFollowRoute_SetState sets 1 before SetCrv */ \
    /* 0x44 */ f32 sEnd;            /* GoalFollowCrv_SetCrv: the end of an open curve, in the direction of travel */ \
    /* 0x48 */ f32 sHint;           /* GoalFollowCrv_SetCrv: where to start looking, or -1 */ \
    /* 0x4C */ s32 state;           /* GoalFollowCrv_SetState, GoalFollowCrv_FBlocked (3), GoalFollowCrvAnim_SetState */ \
    /* 0x50 */ f32 tState;          /* GoalFollowCrv_SetState */ \
    /* 0x54 */ struct CRV *pcrvLast; /* GoalFollowCrv_Update (slot 10): the curve func_001BD718 found, then tested for bit 60 and busy */ \
    /* 0x58 */ u32 result;          /* GoalFollowCrv_Update: func_001BD718's result, 0 to 4 */ \
    /* 0x5C */ f32 hint;            /* GoalFollowCrv_Update: where on the curve to resume (states 1 and 4) */ \
    /* 0x60 */ f32 diff;            /* GoalFollowCrv_Update: func_001BD718's out-argument, SDiffCrv's third */ \
    /* 0x64 */ f32 field_0x64;      /* GoalFollowRoute_SetState sets 10.0 */ \
    /* 0x68 */ f32 nearDist;        /* GoalFollowCrv_Update: the distance limit in states 0 and 1 */ \
    /* 0x6C */ f32 farDist;         /* GoalFollowCrv_Update: the limit in the other states */ \
    /* 0x70 */ f32 distCurve;       /* GoalFollowCrv_Steer: the actor's distance from the curve in the xy plane */ \
    u8 unknown_0x74[0xC]; \
    /* 0x80 */ QW posGoal;          /* the point it steers at: GoalFollowCrv_Activate, GoalFollowCrv_Update; GoalFollowCrvVjoy's Activate and
                                       Update hand it to SetJtVjoyAnchor */ \
    /* 0x90 */ QW velGoal;          /* GoalFollowCrv_Steer: the velocity of posGoal */ \
    /* 0xA0 */ s32 fSnap;           /* GoalFollowCrv_Steer: start posGoal on the curve instead of easing it there; GoalFollowCrv_Init sets 1 */ \
    u8 unknown_0xA4[0xC]; \
    /* 0xB0 */ QW posEnd;           /* GoalFollowCrv_SetCrv: GetPathPosFromS writes the end's position */
#ifdef __cplusplus
struct GOALFOLLOWCRV : GOAL {
    virtual void SetState(int state); /* 15: GoalFollowCrv_SetState, GoalFollowCrvAnim_SetState */
    GOALFOLLOWCRV_FIELDS
};
#else
GOAL_CLASS(GOALFOLLOWCRV, GOAL, GOALFOLLOWCRV_FIELDS)
#endif
#ifndef __cplusplus
#define GOALFOLLOWCRV_C GOAL_FIELDS GOALFOLLOWCRV_FIELDS
#endif

/* 0xA7 (167) GoalFollowCrvAnim, 0xF0 bytes: a GoalFollowCrv that plays an animation goal while it walks (GoalFollowCrvAnim_SetState,
   slot 15). GoalFollowRoute_SetState starts it. */
#define GOALFOLLOWCRVANIM_FIELDS \
    /* 0xC0 */ s32 kind;            /* GoalFollowCrvAnim_SetState: the sgs of the idle animation goal; 8 means "look at ptarget" */ \
    /* 0xC4 */ f32 field_0xC4;     /* GoalFollowCrvAnim_Init sets 1.0 (a method of the class) */ \
    /* 0xC8 */ struct LO *ptarget;  /* GoalFollowCrvAnim_SetState */ \
    u8 unknown_0xCC[0x4]; \
    /* 0xD0 */ QW posLast;          /* GoalFollowCrvAnim_SetState */ \
    /* 0xE0 */ f32 tStuck;          /* GoalFollowCrvAnim_SetState */ \
    u8 unknown_0xE4[0xC];
GOAL_CLASS(GOALFOLLOWCRVANIM, GOALFOLLOWCRV, GOALFOLLOWCRVANIM_FIELDS)

/* 0xA8 (168) GoalFollowCrvVjoy, 0xE0 bytes: a GoalFollowCrv run by a player (a JT: GOAL_JT), which steers the player's virtual joystick
   (JT::PvVjoy()) along the curve. Init func_00144B28, Activate GoalFollowCrvVjoy_Activate, Update GoalFollowCrvVjoy_Update, FillVjoy
   GoalFollowCrvVjoy_FillVjoy. GoalPartnerFollow_SetState (state 0) gets it by class id and sets the three fields below. */
#define GOALFOLLOWCRVVJOY_FIELDS \
    /* 0xC0 */ struct JOY *pjoy;    /* the leader's controller: GoalPartnerFollow_SetState */ \
    /* 0xC4 */ s32 grfbtnCopy;      /* the buttons of pjoy that FillVjoy copies; GoalPartnerFollow_SetState sets 8 */ \
    /* 0xC8 */ f32 tDelay;          /* GoalPartnerFollow_SetState: a random 0.1 to 0.3 */ \
    /* 0xCC */ s32 field_0xCC;      /* GoalGotoPos_Activate sets it */ \
    /* 0xD0 */ f32 field_0xD0;      /* GoalFollowCrvVjoy_Init (func_00144B28, a method of the class) sets 1.0 */ \
    u8 unknown_0xD4[0xC];
GOAL_CLASS(GOALFOLLOWCRVVJOY, GOALFOLLOWCRV, GOALFOLLOWCRVVJOY_FIELDS)

/* 0xAA (170) GoalIdle, 0x50 bytes: GoalIdle_Init, _Activate, _Deactivate, _Update, _SetState (all four agree on every field) */
#define GOALIDLE_FIELDS \
    /* 0x30 */ f32 tScriptLimit;    /* when state 0 (the guard script) gives way to waiting: set on entering states 1 and 2, read by Update */ \
    /* 0x34 */ f32 tWaitLimit;      /* set on entering state 0, read by Update in state 1 */ \
    /* 0x38 */ s32 state;           /* GoalIdle_Init writes -1 */ \
    /* 0x3C */ f32 tState;          /* GoalIdle_SetState: the time of the last state change */ \
    /* 0x40 */ void *pscript;       /* GoalIdle_SetState passes it to SetGuardScript; GoalIdle_Update clears it when the script is done */ \
    u8 unknown_0x44[0xC];
GOAL_CLASS(GOALIDLE, GOAL, GOALIDLE_FIELDS)

/* One spot a GoalSearch looks at (0x20 bytes): its position goes to the follow goal's target. */
struct SEARCHSPOT {
    /* 0x0 */ QW pos;
    /* 0x10 */ QW posLook;       /* PickSearchPoints: the candidate the spot was made from */
};

/* 0xAB (171) GoalSearch, 0xE0 bytes: Init InitSearchBeh, Activate EnterSearchBeh, Deactivate ExitSearchBeh, Update func_00172018,
   SetSearchState, SetSearchGoal, FGoalSearchDone (done), ResetSearchTimers */
#define GOALSEARCH_FIELDS \
    /* 0x30 */ s32 state;           /* SetSearchState; FGoalSearchDone tests -1 */ \
    /* 0x34 */ f32 tState;          /* SetSearchState */ \
    /* 0x38 */ f32 field_0x38;      /* InitSearchBeh, ResetSearchTimers, SetSearchState */ \
    /* 0x3C */ f32 field_0x3C;      /* ResetSearchTimers */ \
    /* 0x40 */ f32 field_0x40;      /* InitSearchBeh */ \
    /* 0x44 */ struct GOAL *pgoalSearch; /* SetSearchGoal */ \
    /* 0x48 */ s32 fChanged;        /* SetSearchGoal, SetSearchState */ \
    u8 unknown_0x4C[0x4]; \
    /* 0x50 */ struct SEARCHSPOT aspot[4]; /* GotoNextSearchPoint (the goal's slot 10 helper, called from SetSearchState): the spots it looks at in turn */ \
    /* 0xD0 */ u32 ispot;           /* GotoNextSearchPoint: the next spot, wrapping after 3 */ \
    u8 unknown_0xD4[0xC];
GOAL_CLASS(GOALSEARCH, GOAL, GOALSEARCH_FIELDS)

#ifdef __cplusplus
#define GOALJUMP_PIPE union { struct PIPE *ppipe; s32 fFacing; };
#else
#define GOALJUMP_PIPE s32 fFacing;
#endif
/* 0xAC (172) GoalJump, 0xA0 bytes: Init GoalJump_Init, GoalJump_Activate, Deactivate GoalJump_Deactivate, Update GoalJump_Update (GoalAnim's
   slots 11 to 13). GoalSnapToPoint_Snap starts it with a point. */
#define GOALJUMP_FIELDS \
    /* 0x50 */ QW posTarget;        /* GoalJump_Activate; GoalSnapToPoint_Snap sets it */ \
    /* 0x60 */ struct LO *ploTarget; /* GoalJump_Activate */ \
    /* 0x64 */ GOALJUMP_PIPE        /* GoalJump_Activate: the pipe of a JT target, else a facing flag (copied to the jumper) */ \
    /* 0x68 */ s32 fTrackTarget;    /* GoalJump_Activate copies it to the jumper; GoalSnapToPoint_Snap sets 1 */ \
    /* 0x6C */ s32 fMatrix;         /* GoalJump_Activate sets it with mat; GoalJump_Update tests it */ \
    /* 0x70 */ struct MATRIX3Q mat; /* GoalJump_Activate; GoalJump_Update hands it to SetGuardHeadingMat */
GOAL_CLASS(GOALJUMP, GOALANIM, GOALJUMP_FIELDS)

/* 0xAD (173) GoalStand, 0x40 bytes: Init GoalStand_Init, Activate GoalStand_Activate, Deactivate GoalStand_Deactivate, Update GoalStand_Update,
   FHandleMessage GoalStand_FHandleMessage, SetState GoalStand_SetState, done FGoalStandDone. State 0 stands in an animation goal (0x9D). */
#define GOALSTAND_FIELDS \
    /* 0x30 */ s32 state;           /* GoalStand_Init writes -1; GoalStand_SetState, GoalStand_Update, FGoalStandDone */ \
    /* 0x34 */ f32 tState;          /* GoalStand_SetState stores the clock on every state change */ \
    /* 0x38 */ struct LO *ptarget;  /* GoalStand_SetState hands it to the animation goal's ptarget */ \
    u8 unknown_0x3C[0x4];
GOAL_CLASS(GOALSTAND, GOAL, GOALSTAND_FIELDS)

/* 0xAF (175) GoalFlinch, 0x60 bytes: Init GoalFlinch_Init, Activate GoalFlinch_Activate, Deactivate GoalFlinch_Deactivate, Update GoalFlinch_Update,
   GoalFlinch_SetState (GoalAnim's slots 11 to 13) */
#define GOALFLINCH_FIELDS \
    /* 0x50 */ s32 stateFlinch;     /* GoalFlinch_Init writes -1; GoalFlinch_SetState; GoalFlinch_Update */ \
    /* 0x54 */ f32 stateF;          /* GoalFlinch_SetState stores the state as a float (one reader: a method of the class) */ \
    /* 0x58 */ f32 tNext;           /* GoalFlinch_SetState (clock plus a random delay); GoalFlinch_Update compares the clock with it */ \
    u8 unknown_0x5C[0x4];
GOAL_CLASS(GOALFLINCH, GOALANIM, GOALFLINCH_FIELDS)

/* 0xB0 (176), 0x40 bytes, no recovered name: Init GoalStun_Init, Activate GoalStun_Activate, Deactivate GoalStun_Deactivate, Update GoalStun_Update,
   SetState GoalStun_SetState, done FGoalStunDone. The brain's command 6 starts it with its object. */
#define GOALB0_FIELDS \
    /* 0x30 */ s32 state;           /* GoalStun_Init writes -1; GoalStun_SetState, FGoalStunDone */ \
    /* 0x34 */ f32 tState;          /* GoalStun_SetState */ \
    /* 0x38 */ f32 tEffect;         /* GoalStun_Update (Update): the clock when it last spawned the hit effect */ \
    /* 0x3C */ void *phitter;       /* GoalStun_Activate hands it to SetSensorLoState; GoalBrain_SetCommand (command 6) sets it */
GOAL_CLASS(GOALB0, GOAL, GOALB0_FIELDS)

/* 0xB1 (177) GoalGrab, 0x70 bytes: GoalGrab_Init, GoalGrab_Activate, GoalAnimLeap_Deactivate, Update func_0017AC90, slot 12
   func_0017B578, GoalAnimLeap_FHandleMessage, GoalAnimLeap_SetState: the guard holds on to its target (sgs 0x17) */
#define GOALGRAB_FIELDS \
    /* 0x50 */ s32 phase;           /* GoalGrab_Init writes -1, GoalAnimLeap_SetState; func_0017B578, GoalAnimLeap_FHandleMessage, NGuardIgnoreIntersection,
                                       GoalBrain_Update read it */ \
    /* 0x54 */ f32 tPhase;          /* GoalAnimLeap_SetState records the current clock */ \
    /* 0x58 */ s32 chit;            /* GoalAnimLeap_FHandleMessage counts the hits; CHitClingingGuard returns it */ \
    /* 0x5C */ struct SO *psoHeld;  /* GoalBrain_SetCommand (command 7) sets it; NGuardIgnoreIntersection compares its poxa; GetGuardAlertOfJt;
                                       GoalGrab_Activate hands it to SetSensorLoState */ \
    /* 0x60 */ s32 field_0x60;      /* func_001431D0 clears it (a function that gets the goal by class id) */ \
    /* 0x64 */ struct ACTVAL *pact; /* GoalAnimLeap_SetState and GoalAnimLeap_UpdateAct maintain the transform act */ \
    u8 unknown_0x68[0x8];
GOAL_CLASS(GOALGRAB, GOALANIM, GOALGRAB_FIELDS)

/* 0xB2 (178), 0x50 bytes, no recovered name: Init GoalB2_Init, Activate GoalB2_Activate, Deactivate GoalB2_Deactivate, Update
   GoalB2_Update, SetState GoalB2_SetState. State 0 watches (0x9E), 1 turns to the picker (GoalNotice), 2 watches with sgs 1. */
#define GOALB2_FIELDS \
    /* 0x30 */ s32 state;           /* GoalB2_Init writes -1; GoalB2_SetState */ \
    /* 0x34 */ f32 tState;          /* GoalB2_SetState */ \
    /* 0x38 */ struct LO *ploCandidate; /* GoalB2_PickTarget (the picker): the guard's best candidate, favoured the next time */ \
    /* 0x3C */ struct LO *ploBlocker; /* GoalB2_PickTarget: the blocker nearest the guard, near the line to the candidate */ \
    /* 0x40 */ struct LO *ppick;    /* GoalB2_PickTarget (the blocker, else the candidate); GoalB2_SetState hands it to GoalNotice's ptarget */ \
    /* 0x44 */ f32 tPickNext;       /* GoalB2_PickTarget: the clock time of the next pick */ \
    u8 unknown_0x48[0x8];
GOAL_CLASS(GOALB2, GOAL, GOALB2_FIELDS)

/* 0xB3 (179), 0x40 bytes, no recovered name: Init GoalAlertStand_Init, Activate GoalAlertStand_Activate, Deactivate GoalAlertStand_Deactivate, Update
   GoalAlertStand_Update, SetState GoalAlertStand_SetState */
#define GOALB3_FIELDS \
    /* 0x30 */ s32 state;           /* GoalAlertStand_Init writes -1; GoalAlertStand_SetState */ \
    u8 unknown_0x34[0xC];
GOAL_CLASS(GOALB3, GOAL, GOALB3_FIELDS)

/* 0xB7 (183) GoalGotoTarget, 0x70 bytes: Init GoalGotoTarget_Init, Activate GoalGotoTarget_Activate, Deactivate GoalGotoTarget_Deactivate, Update GoalGotoTarget_Update,
   SetState GoalGotoTarget_SetState: goes to an object (state 0), or to a point relative to it (1), or alerts at it (2). The brain's command
   16 starts it with the guard's goto target (SetGuardGotoTarget updates the running one). */
#define GOALGOTOTARGET_FIELDS \
    /* 0x30 */ struct LO *ptarget;  /* GoalGotoTarget_SetState: PosLoWorld and ConvertAloPos take it; SetGuardGotoTarget, GoalBrain_SetCommand set it */ \
    u8 unknown_0x34[0xC]; \
    /* 0x40 */ QW offset;           /* GoalGotoTarget_SetState converts it with ConvertAloPos; SetGuardGotoTarget, GoalBrain_SetCommand set it */ \
    /* 0x50 */ s32 state;           /* GoalGotoTarget_Init writes -1; GoalGotoTarget_SetState */ \
    /* 0x54 */ f32 tState;          /* GoalGotoTarget_SetState */ \
    u8 unknown_0x58[0x8]; \
    /* 0x60 */ QW pos;              /* GoalGotoTarget_SetState */
GOAL_CLASS(GOALGOTOTARGET, GOAL, GOALGOTOTARGET_FIELDS)

/* 0xB8 (184), 0x40 bytes, no recovered name: Init GoalCrvRun_Init, Activate GoalCrvRun_Activate, Deactivate GoalCrvRun_Deactivate, SetState
   GoalCrvRun_SetState */
#define GOALB8_FIELDS \
    /* 0x30 */ s32 state;           /* GoalCrvRun_Init writes -1; GoalCrvRun_SetState */ \
    /* 0x34 */ f32 tState;          /* GoalCrvRun_SetState */ \
    /* 0x38 */ f32 field_0x38;      /* GoalCrvRun_Init writes 1.0 */ \
    /* 0x3C */ f32 sTarget;         /* GoalB8_SetTarget sets the end of the guard's curve it heads for; GoalB8_FAtTarget measures the distance to it */
GOAL_CLASS(GOALB8, GOAL, GOALB8_FIELDS)

/* GOALGOTO::state */
enum GOALGOTOSTATE {
    GOALGOTOSTATE_None = -1,
    GOALGOTOSTATE_Idle = 0,
    GOALGOTOSTATE_FollowPath = 1,
    GOALGOTOSTATE_FollowToLink = 2, /* to the first link of the path */
    GOALGOTOSTATE_FollowRoute = 3,  /* along that link's route */
    GOALGOTOSTATE_Wait = 4,
    GOALGOTOSTATE_Snap = 5
};

/* 0xBA (186) GoalGoto, 0xD0 bytes: Init func_0017D360, Activate func_0017D3B0, Deactivate func_0017D408, Update func_0017D6C8,
   GoalGoto_SetState, GoalGoto_FindPath (finds the path), GoalGoto_FArrived */
#define GOALGOTO_FIELDS \
    /* 0x30 */ s32 state;           /* GoalGoto_Init writes -1; GoalGoto_SetState, GoalGoto_FArrived, GoalGoto_FBlocked (states 1 and 2 follow the curve) */ \
    /* 0x34 */ f32 tState;          /* GoalGoto_SetState: the clock at the last state change */ \
    /* 0x38 */ s32 field_0x38;      /* GoalGoto_Activate adds it to the guard's sgs unless -1, GoalGoto_Deactivate removes it; GoalGoto_Init writes -1; GoalFlee_SetState, GoalGotoTarget_SetState set 0x1C */ \
    u8 unknown_0x3C[0x4]; \
    /* 0x40 */ struct GOALTARGET target;   /* SetGoalTarget; GoalGoto_FindPath resolves it */ \
    /* 0x60 */ struct GOALTARGET targetResolved; /* GoalGoto_FindPath: target, or the near end of the path */ \
    /* 0x80 */ struct GOALTARGET targetSnap; /* GoalGoto_SetState (state 5) copies it to the snap goal's target */ \
    /* 0xA0 */ f32 tReplan;         /* the clock at the last GoalGoto_Replan; GoalGoto_Init and SetGoalTarget write -FLT_MAX */ \
    /* 0xA4 */ s32 stampPzgraph;    /* the path graph's stamp at the last plan: GoalGoto_Update plans again when it changes */ \
    /* 0xA8 */ struct LO *ptarget;  /* GoalGotoTarget_SetState; GoalGoto_SetState hands it to the animation and follow goals */ \
    /* 0xAC */ s32 field_0xAC;      /* GoalGotoTarget_SetState sets 1; GoalGoto_SetState tests it */ \
    /* 0xB0 */ f32 field_0xB0;     /* reader: ExecuteGuardScriptCmd stores the command's float */ \
    /* 0xB4 */ s32 cpzlink;         /* GoalGoto_FindPath: the path's links */ \
    /* 0xB8 */ struct PZLINK *apzlink[1]; /* GoalGoto_FindPath; GoalGoto_SetState hands the first word to the route goal */ \
    /* 0xBC */ s32 fStraight;       /* GoalGoto_FindPath: no path search; GoalGoto_SetState copies it to the follow goal */ \
    /* 0xC0 */ s32 fLink;           /* GoalGoto_FindPath: a partial path is fine; SetSearchState, GoalGotoTarget_SetState, GoalFlee_SetState set 1 */ \
    u8 unknown_0xC4[0xC];
GOAL_CLASS(GOALGOTO, GOAL, GOALGOTO_FIELDS)

/* 0xBD (189) GoalFlee, 0x50 bytes: Init GoalFlee_Init, Activate GoalFlee_Activate, Deactivate GoalFlee_Deactivate, Update GoalFlee_Update,
   SetState GoalFlee_SetState, done FGoalFleeDone. The brain's command 18 starts it. */
#define GOALFLEE_FIELDS \
    /* 0x30 */ s32 state;           /* -1 before Activate, 0 idle, 1 run, 2 alert (SetState); FGoalFleeDone tests -1 */ \
    /* 0x34 */ f32 tState;          /* the clock at the last state change (SetState) */ \
    /* 0x38 */ struct LO *ptarget;  /* GoalFlee_Activate hands it to SetGuardAlertObject (the guard's alert object); SetState gives it to the
                                       idle goal; GoalBrain_SetCommand (command 18) sets it */ \
    /* 0x3C */ f32 tTarget;         /* GoalFlee_PickFleePoint records the time when it selects a flee target */ \
    /* 0x40 */ f32 field_0x40;      /* GoalBrain_SetCommand (command 18): the command's float */ \
    u8 unknown_0x44[0xC];
GOAL_CLASS(GOALFLEE, GOAL, GOALFLEE_FIELDS)

/* 0xBE (190) GoalFollowRoute, 0x50 bytes: Init GoalFollowRoute_Init, Activate GoalFollowRoute_Activate, Deactivate GoalFollowRoute_Deactivate, Update GoalFollowRoute_Update,
   done FGoalFollowRouteDone, NextWaypoint GoalFollowRoute_NextWaypoint, SetState GoalFollowRoute_SetState */
#define GOALFOLLOWROUTE_FIELDS \
    /* 0x30 */ struct ROUTE *proute; /* NextWaypoint, SetState */ \
    /* 0x34 */ s32 index;           /* the waypoint being walked to (NextWaypoint increments it) */ \
    /* 0x38 */ s32 state;           /* -1 before Activate (Init sets it, done tests it), 0 walking, 1 acting at the waypoint */ \
    /* 0x3C */ f32 tState;          /* the clock at the last state change */ \
    /* 0x40 */ f32 tEnd;            /* SetState state 0: the clock when the walk should be over */ \
    u8 unknown_0x44[0xC];
GOAL_CLASS(GOALFOLLOWROUTE, GOAL, GOALFOLLOWROUTE_FIELDS)

/* 0xBF (191) GoalSnapToPoint, 0x50 bytes: Init GoalSnapToPoint_Init, Activate GoalSnapToPoint_Activate, Deactivate GoalSnapToPoint_Deactivate, Update GoalSnapToPoint_Update,
   Snap GoalSnapToPoint_Snap. GoalFollowRoute_SetState and the brain's command 19 start it with a point. */
#define GOALSNAPTOPOINT_FIELDS \
    /* 0x30 */ struct GOALTARGET target; /* GoalSnapToPoint_Snap resolves it (PosGoalTarget) and snaps the guard to the surface below */
GOAL_CLASS(GOALSNAPTOPOINT, GOAL, GOALSNAPTOPOINT_FIELDS)

/* 0xC0 (192) GoalFollowCurve, 0x60 bytes: Init GoalFollowCurve_Init, Activate GoalFollowCurve_Activate, Deactivate GoalFollowCurve_Deactivate, Update GoalFollowCurve_Update,
   Advance GoalFollowCurve_Advance */
#define GOALFOLLOWCURVE_FIELDS \
    /* 0x30 */ struct LO *pcrv;     /* reader: ExecuteGuardScriptCmd (type 6, guard mode -1) stores the found curve object here (guess) */ \
    /* 0x34 */ s32 fForward;        /* the same: the command's word b; 0 runs s down the curve (GoalFollowCurve_Advance) */ \
    /* 0x38 */ f32 s;               /* the curve parameter, -1.0 before Activate (Init); ExecuteGuardScriptCmd copies the source's value in */ \
    u8 unknown_0x3C[0x4]; \
    /* 0x40 */ QW pos;              /* GoalFollowCurve_Activate (Activate, a method of the class) stores the curve's closest point */ \
    /* 0x50 */ struct LO *poidOther; /* reader: ExecuteGuardScriptCmd stores the object of the command's word c (guess) */ \
    /* 0x54 */ s32 field_0x54;      /* GoalFollowCurve_Activate (Activate, a method) copies it to the goto goal's 0xAC */ \
    /* 0x58 */ s32 field_0x58;      /* reader: ExecuteGuardScriptCmd stores the script's flag 0x4C */ \
    u8 unknown_0x5C[0x4];
GOAL_CLASS(GOALFOLLOWCURVE, GOAL, GOALFOLLOWCURVE_FIELDS)

/* GoalGotoPos: a partner walks to a position. Activate GoalGotoPos_Activate (it hands the first four words to a GoalFollowCrvVjoy),
   GoalGotoPos_SetPos, GoalGotoPos_FArrived. The size is not measured. */
#define GOALGOTOPOS_FIELDS \
    /* 0x30 */ s32 fSimple;         /* GoalGotoPos_SetPos walks a straight line; Activate copies it to GOALFOLLOWCRV::field_0x40 */ \
    /* 0x34 */ f32 field_0x34;      /* Activate copies it to GOALFOLLOWCRV::field_0x64 */ \
    /* 0x38 */ s32 field_0x38;      /* to 0xCC of the GoalFollowCrvVjoy */ \
    /* 0x3C */ f32 field_0x3C;      /* to GOALFOLLOWCRVVJOY::field_0xD0 */ \
    /* 0x40 */ QW posGoal;          /* GoalGotoPos_SetPos */
GOAL_CLASS(GOALGOTOPOS, GOAL, GOALGOTOPOS_FIELDS)

/* 0xC2 (194) GoalPartnerFollow, 0xA0 bytes: a partner (a JT: GOAL_JT) follows the leader. Init GoalPartnerFollow_Init, Activate
   GoalPartnerFollow_Activate, Deactivate GoalPartnerFollow_Deactivate, Update GoalPartnerFollow_Update; GoalPartnerFollow_SetState */
#define GOALPARTNERFOLLOW_FIELDS \
    /* 0x30 */ struct LO *ploLeader; /* the leader it follows: GoalPartnerFollow_PpathzoneTarget, GoalPartnerFollow_SetState */ \
    u8 unknown_0x34[0xC]; \
    /* 0x40 */ QW offset;           /* GoalPartnerFollow_UpdateFollowCrv turns it by the leader's matrix and adds it to the place it heads for; SetStepPartnerFollow sets it */ \
    /* 0x50 */ QW posHome;          /* GoalPartnerFollow_UpdateFollowCrv: where the leader was at the last plan; GoalPartnerFollow_Update plans again when it has moved away */ \
    /* 0x60 */ s32 state;           /* GoalPartnerFollow_SetState; Activate sets 0, Deactivate -1 through it */ \
    /* 0x64 */ f32 tState;          /* GoalPartnerFollow_SetState: the time of the change */ \
    /* 0x68 */ f32 field_0x68;      /* GoalPartnerFollow_UpdateFollowCrv scales the leader's velocity by it; GoalPartnerFollow_Init (Init) sets this and the next four */ \
    /* 0x6C */ f32 dMin;            /* GoalPartnerFollow_Update: the distances to the leader between which the animation speed goes from svtNear */ \
    /* 0x70 */ f32 dMax;            /* to svtFar */ \
    /* 0x74 */ f32 svtNear; \
    /* 0x78 */ f32 svtFar; \
    u8 unknown_0x7C[0x4]; \
    /* 0x80 */ QW posWarp;          /* GoalPartnerFollow_SetState (state 1) passes it to WarpJtToPoint */ \
    /* 0x90 */ struct LO *ploTarget; /* GoalPartnerFollow_SetState (state 2) hands it to the attack goal it starts */ \
    u8 unknown_0x94[0xC];
GOAL_CLASS(GOALPARTNERFOLLOW, GOAL, GOALPARTNERFOLLOW_FIELDS)

/* GOALPARTNERFOLLOW::state */
enum GOALPARTNERFOLLOWSTATE {
    GOALPARTNERFOLLOWSTATE_Nil = -1,
    GOALPARTNERFOLLOWSTATE_Follow = 0,  /* walks after the leader */
    GOALPARTNERFOLLOWSTATE_Warp = 1,
    GOALPARTNERFOLLOWSTATE_Attack = 2
};

/* GOALPARTNERATTACK::state */
enum GOALPARTNERATTACKSTATE {
    GOALPARTNERATTACKSTATE_Nil = -1,
    GOALPARTNERATTACKSTATE_Face = 0,       /* turns to the target */
    GOALPARTNERATTACKSTATE_Approach = 1,
    GOALPARTNERATTACKSTATE_Attack = 2,
    GOALPARTNERATTACKSTATE_Jump = 3,       /* GoalPartnerAttackSly only */
    GOALPARTNERATTACKSTATE_JumpAttack = 4  /* GoalPartnerAttackSly only */
};

/* 0xC3 (195) GoalPartnerAttackMurray, 0xC4 (196) GoalPartnerAttackBentley, 0xC5 (197) GoalPartnerAttackSly: three classes of 0x40 bytes
   with the same layout and the same shape of methods (Init, Activate, Deactivate GoalPartnerAttackMurray_Deactivate/GoalPartnerAttackBentley_Deactivate/GoalPartnerAttackSly_Deactivate, Update,
   FillVjoy, SetState GoalPartnerAttackMurray_SetState/GoalPartnerAttackBentley_SetState, FIdle). GoalPartnerFollow_SetState starts the one of the partner's class. */
#define GOALPARTNERATTACK_FIELDS \
    /* 0x30 */ s32 state;           /* the SetState methods; the FIdle methods test -1 */ \
    /* 0x34 */ f32 tState;          /* the SetState methods */ \
    /* 0x38 */ struct LO *ploTarget; /* GoalPartnerFollow_SetState sets it before Activate */ \
    u8 unknown_0x3C[0x4];
GOAL_CLASS(GOALPARTNERATTACK, GOAL, GOALPARTNERATTACK_FIELDS)

#ifdef __cplusplus
#if defined(__mips__)
SLY2_SIZE_CHECK(GOALBRAIN, 0xB0);
SLY2_SIZE_CHECK(GOALANIM, 0x50);
SLY2_SIZE_CHECK(GOALTRACK, 0x60);
SLY2_SIZE_CHECK(GOALHIT, 0xC0);
SLY2_SIZE_CHECK(GOALREACT, 0x50);
SLY2_SIZE_CHECK(GOALNOTICE, 0x60);
SLY2_SIZE_CHECK(GOALFOLLOWCRV, 0xC0);
SLY2_SIZE_CHECK(GOALFOLLOWCRVANIM, 0xF0);
SLY2_SIZE_CHECK(GOALIDLE, 0x50);
SLY2_SIZE_CHECK(GOALJUMP, 0xA0);
SLY2_SIZE_CHECK(GOALSTAND, 0x40);
SLY2_SIZE_CHECK(GOALFLINCH, 0x60);
SLY2_SIZE_CHECK(GOALB0, 0x40);
SLY2_SIZE_CHECK(GOALGRAB, 0x70);
SLY2_SIZE_CHECK(GOALB2, 0x50);
SLY2_SIZE_CHECK(GOALB3, 0x40);
SLY2_SIZE_CHECK(GOALGOTOTARGET, 0x70);
SLY2_SIZE_CHECK(GOALB8, 0x40);
SLY2_SIZE_CHECK(GOALGOTO, 0xD0);
SLY2_SIZE_CHECK(GOALFLEE, 0x50);
SLY2_SIZE_CHECK(GOALFOLLOWROUTE, 0x50);
SLY2_SIZE_CHECK(GOALSNAPTOPOINT, 0x50);
SLY2_SIZE_CHECK(GOALFOLLOWCURVE, 0x60);
SLY2_SIZE_CHECK(GOALFOLLOWCRVVJOY, 0xE0);
SLY2_SIZE_CHECK(GOALPARTNERFOLLOW, 0xA0);
SLY2_SIZE_CHECK(GOALPARTNERATTACK, 0x40);
SLY2_OFFSET_CHECK(GOALFOLLOWCRV, posGoal, 0x80);
SLY2_OFFSET_CHECK(GOALFOLLOWCRVVJOY, pjoy, 0xC0);
SLY2_OFFSET_CHECK(GOALPARTNERFOLLOW, posWarp, 0x80);
SLY2_OFFSET_CHECK(GOALPARTNERATTACK, ploTarget, 0x38);
SLY2_OFFSET_CHECK(GOALHIT, args, 0x50);
SLY2_OFFSET_CHECK(GOALHIT, tJolt, 0xB0);
SLY2_OFFSET_CHECK(GOALGRAB, psoHeld, 0x5C);
SLY2_OFFSET_CHECK(GOALJUMP, mat, 0x70);
SLY2_OFFSET_CHECK(GOALGOTO, fLink, 0xC0);
SLY2_OFFSET_CHECK(GOALFOLLOWCRVANIM, tStuck, 0xE0);
SLY2_OFFSET_CHECK(GOALGOTOTARGET, pos, 0x60);
SLY2_OFFSET_CHECK(GOALBRAIN, tRetry, 0xA4);
#endif
#endif
#endif
