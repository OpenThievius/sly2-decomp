/* SPDX-License-Identifier: GPL-3.0-or-later */
/* STEPGUARD, a guard: class 56 of retail's class table, 0x1010 bytes, derived from STEP (include/step.h). Like JT it has no vtable
   of its own in the table; its eleven subclasses (57 to 67, 0x1010 to 0x10A0 bytes) share its methods: HandleStepguardMessage (5),
   RemoveStepguardLoHierarchy (12), PostGuardLoad (15), UpdateGuard (16), RemoveStepguardHierarchy (22), AddStepguardHierarchy (23),
   OnGuardAdd (26), OnGuardRemove (27), CloneGuard (41), NGuardIgnoreIntersection (61), FAbsorbGuardWkr (75), FIsGuardInvulnerable (76),
   NGuardAlertLevel (77), GrfGuardCustomXps (85), FIsGuardWkrLethal (86), SetGuardHide (87), and two slots of its own (88, 89).
   Sly 1 names the class STEPGUARD (sly1 include/stepguard.h, CC0), and so do the names recovered from it. A field here is read or set by one of those methods (slot given) or by
   two other readers that agree, or by one function that is certainly guard code (it also reads named STEPGUARD fields of the same
   object, or gets the object from a guard method). Below it: two subclasses whose own methods the class table names (ZONEGUARD, class
   60; STEPGUARD61, class 61; class 59 is goalpost.h's STEPGUARDPOSTS) and SRC_DAMAGE, the source GUARDDAMAGE (guard.h) watches.
   C++ only. */
#ifndef SLY2_STEPGUARD_H
#define SLY2_STEPGUARD_H
#include "step.h"
#include "guard.h"
#include "clq.h"

#define CID_STEPGUARD 0x38 /* STEPGUARD's class in the class table (FIsBasicDerivedFrom) */

struct RIGOBJ;
struct ACT;
struct ASEG;
struct ASEGA;
struct HITFXDEF;
struct GOALSTACK;
struct HITFX;

/* the object that damages a guard (GUARDDAMAGE::psrc, guard.h): an SO subclass (class not known; UpdateGuardDamage calls its slot 73 with
   the guard's position). The work item SetGuardDamageState builds takes both words. */
struct SRC_DAMAGE : SO {
    u8 unknown_0x150[0x34]; /* SO is 0x150 bytes (so.h): a fixed pad, not 0x184 - sizeof(SO), which a 64-bit host cannot size */
    /* 0x184 */ s32 ndamage; /* SetGuardDamageState (the damage), HandleStepguardMessage (message 4 ignores a source without damage) */
    /* 0x188 */ s32 grftak;  /* SetGuardDamageState, UpdateGuardDamage (FInvulnerable's argument) */
};

/* one queued guard action, 16 bytes: the object it looks for, the loot it gives the prize spewer and the number of prizes to spew */
struct GUARDACT { s32 oid; s32 unk4; s32 idLoot; s32 cprize; };

struct STEPGUARD : STEP {
    virtual void *Slot88();             /* 88: PloPickGuardTarget; GoalBrain_ChooseNextCommand uses its result */
    virtual int Slot89(struct HITFX *phitfx); /* 89: FCanGuardSenseStimulus (it takes a hit effect, which PhitfxChooseForGuard hands it) */
    /* 0x2C0 */ u64 grfsgs; /* GrfGuardCustomXps (85); NGuardAlertLevel (77), UpdateGuardPrizeState */
    u8 unknown_0x2C8[0x4];
    /* 0x2CC */ LM field_0x2CC; /* a delay range (clq.h's LM): ExecuteGuardScriptCmd (command 1) copies it from the script, GoalIdle_RollScriptLimit draws
                                   a goal's next time from it (GRandInRange(gMin, gMax), never while gMin is 0): two readers */
    /* 0x2D4 */ LM field_0x2D4; /* the same: ExecuteGuardScriptCmd (command 2), GoalIdle_RollWaitLimit */
    /* 0x2DC */ u8 scratch[0xC]; /* SetGuardIdleVariant clears it (memset 0xC) */
    /* 0x2E8 */ sptr field_0x2E8; /* OnGuardRemove (27); SetGuardIdleVariant (the variant, compared and set) */
    /* 0x2EC */ struct LO *field_0x2EC; /* PostGuardLoad (15) */
    /* 0x2F0 */ struct HOME *phome; /* OnGuardAdd (26), PostGuardLoad (15) */
    u8 unknown_0x2F4[0xC];
    /* 0x300 */ QW posHome; /* OnGuardAdd (26) */
    /* 0x310 */ f32 radHome; /* OnGuardAdd (26) */
    /* 0x314 */ f32 gNear; /* GoalNotice_Update: the distance under which it stops following (state 3) */
    /* 0x318 */ f32 gFar; /* GoalNotice_Update: the distance over which it starts following (state 0) */
    /* 0x31C */ LM lmHorizontalDistance; /* InitGuard (0x205EB8, the init subclass inits call first) stores 300 and 450 (swc1); GoalAlertStand_PosFindStand copies it (and lm) and clamps the target's
                                           horizontal distance by it (GLimitLm before SetVectorCylind): two readers */
    /* 0x324 */ LM lm; /* GoalAlertStand_Update passes its address to FCheckLm (an embedded LM; size to fDown, a guess); one reader */
    /* 0x32C */ s32 fDown; /* GoalStun_SetState */
    /* 0x330 */ s32 field_0x330; /* OnGuardRemove (27) */
    /* 0x334 */ s32 field_0x334; /* GoalHit_Activate (a guard goal: it also reads field_0x35C, heading and radHeading of this object) */
    /* 0x338 */ s32 field_0x338; /* OnGuardAdd (26); FIsGuardWkrLethal (86) */
    /* 0x33C */ s32 field_0x33C; /* OnGuardAdd (26); GoalPostRun_SetState */
    /* 0x340 */ s32 field_0x340; /* OnGuardAdd (26) */
    /* 0x344 */ s32 field_0x344; /* OnGuardAdd (26) */
    /* 0x348 */ struct ASEG *paseg; /* GoalBrain_FHandleMessage (guard code: it reads field_0x340 and field_0x344 beside it) applies it
                                      with ApplyAsegToHandle into pasega while field_0x344 stays positive; one reader */
    /* 0x34C */ struct ASEGA *pasega; /* RemoveStepguardLoHierarchy (slot 12) retracts it, UpdateGuard (16) releases it once FAsegaGone */
    /* 0x350 */ s32 grftakCommand9; /* InitGuard stores 0x20F800; GoalBrain_FHandleMessage: under command 9 a hit whose grftak misses
                                       it is ignored: two readers */
    /* 0x354 */ s32 grftakCommandA; /* the same for command 0xA; InitGuard stores 0x29FF7E */
    /* 0x358 */ s32 grftakCommandB; /* the same for command 0xB; InitGuard stores 0xF800 */
    /* 0x35C */ struct HITFX *phitfx; /* the guard's hit effect: GoalHit_Activate, GoalHit_Deactivate, GoalFlinch_Activate and GoalFlinch_Deactivate pass its
                                        address to ReplaceSwHitFx, which replaces it; GoalHit_Update and GoalFlinch_Update move it (HITFX::pos) to
                                        the guard (was field_0x35C) */
    /* 0x360 */ f32 field_0x360; /* OnGuardRemove (27) */
    /* 0x364 */ s32 field_0x364; /* GetGuardAlertOfJt (the sensing score function, certain guard code): gates holding and alert level 2 */
    /* 0x368 */ LM field_0x368; /* GetGuardAlertOfJt passes its address to FCheckLm while the guard is in sgs 0x17 (an embedded LM) */
    /* 0x370 */ LM field_0x370; /* the same, otherwise */
    /* 0x378 */ f32 field_0x378; /* GetGuardAlertOfJt: alert level 2 range */
    /* 0x37C */ s32 field_0x37C; /* GetGuardAlertOfJt: gates alert level 1 */
    /* 0x380 */ LM field_0x380; /* GetGuardAlertOfJt passes its address to FCheckLm for level 1 */
    /* 0x388 */ f32 field_0x388; /* GetGuardAlertOfJt: alert level 1 range */
    /* 0x38C */ struct BASIC *pbasicAlert; /* SetGuardAlertObject (the object its alert is made for), GetGuardAlertOfJt, GoalBrain_Update */
    /* 0x390 */ struct LO *field_0x390; /* the object the guard keeps picking while it is active (grfo bit 60): PloPickGuardTarget and
                                             func_0014B290 read its grfo and return it; OnGuardRemove (27) clears it */
    /* 0x394 */ s32 cgroup; /* UpdateGuardSensor */
    /* 0x398 */ s32 agroup[3]; /* UpdateGuardSensor */
    /* 0x3A4 */ s32 csensed; /* UpdateGuardSensor */
    /* 0x3A8 */ s32 cignoredClass; /* ClearGuardIgnoredClasses */
    /* 0x3AC */ s32 aignoredClass[5]; /* RemoveGuardIgnoredClass, FIsGuardIgnoredClass (they agree: the list after cignoredClass; five words up to cclassFilter) */
    /* 0x3C0 */ s32 cclassFilter; /* ClearGuardClassFilters */
    /* 0x3C4 */ s32 aclassFilter[2]; /* RemoveGuardClassFilter, AddGuardClassFilter (they agree; AddGuardClassFilter stops at two) */
    /* 0x3CC */ struct ALERT *palert; /* SetGuardAlertObject: PalertEnsure's result (UpdateGuardSensor) */
    /* 0x3D0 */ s32 blocked; /* func_0020A298 */
    /* 0x3D4 */ s32 field_0x3D4; /* GoalNotice_FGiveUp (certain guard code: it hands palert of the same guard to func_0020A7E0 unless this is set) */
    /* 0x3D8 */ s32 cprize; /* InitGuard stores -1; GoalKnockDown_Activate passes it to OnDifficultyBreak (cprize), counting the
                               queued 0x2B3 guard acts instead while it is negative: two readers */
    u8 unknown_0x3DC[0x4];
    /* 0x3E0 */ QW posPrize; /* GoalKnockDown_Activate (lq): ConvertAloPos turns it into the world position OnDifficultyBreak gets; one reader */
    /* 0x3F0 */ s32 dPrize; /* InitGuard stores -200; GoalKnockDown_Activate passes it to OnDifficultyBreak (dPrize): two readers */
    /* 0x3F4 */ struct LO *field_0x3F4; /* PostGuardLoad (15); SetGuardPrizeState */
    /* 0x3F8 */ struct LO *field_0x3F8; /* PostGuardLoad (15); SetGuardPrizeState */
    /* 0x3FC */ s32 state; /* SetGuardPrizeState */
    /* 0x400 */ f32 tState; /* SetGuardPrizeState */
    /* 0x404 */ GUARDACT aguardact[8]; /* UpdateGuardPrizeState, StartGuardQueuedPrize, RefGuardQueuedActions */
    /* 0x484 */ s32 cguardact; /* UpdateGuardPrizeState and StartGuardQueuedPrize (two readers) */
    /* 0x488 */ s32 iguardactCur; /* StartGuardQueuedPrize, RefGuardQueuedActions */
    /* 0x48C */ s32 fActionDone; /* StartGuardQueuedPrize */
    /* 0x490 */ s32 fEnabled; /* QueueGuardPrizeAction, QueueGuardAction (two readers agree): nonzero lets a guard act be queued; OnGuardRemove (27) clears it */
    /* 0x494 */ struct RIGOBJ *prig; /* OnGuardAdd (26); UpdateGuardPrizeState, StartGuardQueuedPrize, SetGuardPrizeState */
    /* 0x498 */ struct FALLCHECK *pfallcheck; /* PostGuardLoad (15), OnGuardAdd (26); UpdateGuard (16) passes it to UpdateFallCheck */
    /* 0x49C */ struct GUARDDAMAGE *pdamage; /* PostGuardLoad (15), OnGuardAdd (26), HandleStepguardMessage (5), UpdateGuard (16) */
    /* 0x4A0 */ s32 field_0x4A0; /* OnGuardRemove (27) sets it to 1 */
    /* 0x4A4 */ s32 field_0x4A4; /* InitPatrolGuard */
    u8 unknown_0x4A8[0x8];
    /* 0x4B0 */ QW posCopy; /* UpdateGuard (16): a copy of *ppos; GoalBrain_SetCommand (command 19) hands it to the snap goal */
    /* 0x4C0 */ s32 canim; /* PguardanimBestMatch: entries in the table at 0x4D0 */
    u8 unknown_0x4C4[0xC];
    /* 0x4D0 */ GUARDANIM aanim[0x20]; /* PguardanimBestMatch, BindGuardAnimrefs, CloneGuardAnimrefs: 0x400 bytes up to the arrays */
    /* 0x8D0 */ ANIMREF aarefA[26]; /* BindGuardAnimrefs, CloneGuardAnimrefs (two readers agree) */
    /* 0xA70 */ ANIMREF aarefB[26]; /* the same; GoalHitA1_Activate points a GoalHit at one of them */
    /* 0xC10 */ ANIMREF aarefC[26]; /* the same */
    /* 0xDB0 */ JUMPER jumper; /* StartAnimref: the pinst of a kind-2 ANIMREF (StartJumpAnim clears 0x70 bytes of it and calls InitJumper on it) */
    /* 0xE20 */ u8 diranim[0x40]; /* StartAnimref: the pinst of a kind-3 ANIMREF (StartDirAnim clears 0x40 bytes of it: its DIRANIM) */
    /* 0xE60 */ struct HITFXDEF *phitfxdef; /* func_0020B140 (guard code: it sets tMin) spawns its hit effect from it, from the world's
                                              phitfxdef2C6 (sw.h) when it is 0; one reader */
    /* 0xE64 */ s32 sensing; /* FIsGuardSensing */
    /* 0xE68 */ s32 field_0xE68; /* FCanGuardSenseStimulus (89) */
    /* 0xE6C */ f32 field_0xE6C; /* ResetSearchTimers (GoalSearch; it also reads field_0xE78 of the same guard): GRandInRange's minimum */
    /* 0xE70 */ f32 field_0xE70; /* the same: its maximum */
    /* 0xE74 */ struct LO *field_0xE74; /* FSearchGoalNear (a guard goal: it also reads grf and field_0xE78) compares the guard's horizontal
                                          distance with its position (PosLoWorld); one reader */
    /* 0xE78 */ s32 field_0xE78; /* OnGuardAdd (26); ResetSearchTimers tests 1; func_0016F148 (a subclass init) sets 1 */
    /* 0xE7C */ f32 field_0xE7C; /* GoalFlinch_SetState (a goal of the guard: guard code): GRandInRange's minimum for its next flinch delay */
    /* 0xE80 */ f32 field_0xE80; /* the same: its maximum */
    /* 0xE84 */ s32 field_0xE84; /* OnGuardAdd (26) */
    /* 0xE88 */ s32 field_0xE88; /* OnGuardAdd (26) */
    /* 0xE8C */ struct ASEG *pasegB; /* GoalBrain_FHandleMessage applies it with ApplyAsegToHandle into pasegaB while field_0xE88 stays
                                       positive (as paseg/pasega above); one reader */
    /* 0xE90 */ struct ASEGA *pasegaB; /* the same: ApplyAsegToHandle's handle */
    /* 0xE94 */ s32 field_0xE94; /* OnGuardRemove (27) clears it; func_0020A518 appends to field_0xE98 while it is below 8 (it compares a copy unsigned) */
    /* 0xE98 */ s32 field_0xE98[8]; /* func_0020A518 (a guard method beside AddGuardAimOid: the same append, bounded by 8) */
    /* 0xEB8 */ s32 aoid[8]; /* ResolveGuardAimObjects: object ids to look up; AddGuardAimOid appends one, PloEnsureGuardAimObject appends 0x2CC */
    /* 0xED8 */ s32 caoid; /* ResolveGuardAimObjects (a signed loop bound); AddGuardAimOid (bounded by 8, it compares a copy unsigned), PloEnsureGuardAimObject */
    /* 0xEDC */ struct LO *afound[8]; /* ResolveGuardAimObjects: the objects found; PloEnsureGuardAimObject stores PloNew's result and returns the first */
    /* 0xEFC */ s32 cfound; /* ResolveGuardAimObjects: entries in afound; PloEnsureGuardAimObject */
    /* 0xF00 */ struct AIMSTATE *paimstate; /* UpdateGuard (16): while it is set, UpdateGuard waits for its animref to finish */
    /* 0xF04 */ f32 tCooldown; /* a clock time: GoalHit_Activate clears it; FFindNoticeSense and GoalNotice_SetState compare the clock with it
                                (lwc1), GoalPostWatch_SetState sets it to the clock plus a random wait or to FLT_MAX */
    /* 0xF08 */ struct XF *paim; /* SetGuardAim: the aim transform */
    /* 0xF0C */ void *pact; /* SetGuardAim: what CreateXfAct1 returned for it; ReleaseAct gets its address */
    /* 0xF10 */ struct XF *field_0xF10; /* SetGuardAim: its third argument */
    u8 unknown_0xF14[0xC];
    /* 0xF20 */ QW vecLook; /* SetGuardAim: its fourth argument */
    /* 0xF30 */ s32 field_0xF30; /* func_0020A818 (PsenseFindNotice passes it the guard): while 0 it looks for another guard of the
                                    knowledge with fFlag set; one reader */
    /* 0xF34 */ s32 field_0xF34; /* func_0020A818: while 0 it checks the guard against the camera frustum; one reader */
    u8 unknown_0xF38[0x4];
    /* 0xF3C */ s32 fFlag; /* GoalTrack_FHandleMessage; GoalTrack_Activate sets it, GoalTrack_Deactivate clears it */
    /* 0xF40 */ s32 fActive; /* GoalNotice_Update: tested before func_0020B140 runs; one reader */
    /* 0xF44 */ f32 tMin; /* GoalNotice_Update: the clock must have reached it; one reader */
    /* 0xF48 */ LM lmDistance; /* FCanSpotTarget passes its address to FCheckLm (an embedded LM, 8 bytes): the sight distance range; one reader */
    /* 0xF50 */ LM lmYaw; /* FCanSpotTarget (FCheckLm): the yaw range */
    /* 0xF58 */ LM lmPitch; /* FCanSpotTarget (FCheckLm): the pitch range */
    /* 0xF60 */ s32 field_0xF60; /* GoalStand_SetState */
    /* 0xF64 */ struct SENSOR *psensor; /* OnGuardAdd (26), FCanGuardSenseStimulus (89), CloneGuard (41) */
    /* 0xF68 */ struct LO *ptargetGoto; /* SetGuardGotoTarget; GoalBrain_SetCommand (command 16) hands it to the goto-target goal, which reads its position */
    u8 unknown_0xF6C[0x4];
    /* 0xF70 */ QW posGoto; /* SetGuardGotoTarget; GoalBrain_SetCommand (command 16) */
    /* 0xF80 */ s32 modePath; /* ClearGuardPathMode, SetGuardPathTarget; AddGuardPathAxisXps switches on it (0 to 3) */
    /* 0xF84 */ void *ptargetPath; /* ClearGuardPathMode, SetGuardPathTarget; AddGuardPathAxisXps (the slot-82 call's object); GoalB8_SetTarget passes it to SMaxCrv/SMinCrv */
    /* 0xF88 */ f32 sPath; /* SetGuardPathTarget (FindCrvClosestPointAll out), AddGuardPathAxisXps */
    /* 0xF8C */ s32 nPath; /* SetGuardPathTarget; GoalB8_SetTarget stores a flag (sPath below the curve's end) */
    /* 0xF90 */ void *prefPath; /* SetGuardPathTarget; AddGuardPathAxisXps (its PosLoWorld) */
    /* 0xF94 */ s32 cploCandidate; /* SetGuardRefLists fills it and aploCandidate from its first list (RefSetArgArrayFromList, at most 4);
                                      GoalB2_PickTarget walks them; OnGuardRemove (27) clears it; GoalBrain_FHasRefLists tests it (was field_0xF94) */
    /* 0xF98 */ struct LO *aploCandidate[4]; /* SetGuardRefLists, GoalB2_PickTarget (PosLoWorld of each): two readers agree */
    /* 0xFA8 */ s32 cploBlocker; /* the same for the second list (was field_0xFA8) */
    /* 0xFAC */ struct LO *aploBlocker[4]; /* SetGuardRefLists, GoalB2_PickTarget (PosLoWorld of each): two readers agree */
    /* 0xFBC */ s32 mode; /* SetGuardMode, GoalBrain_ChooseNextCommand, SetSwGuardsFrozen */
    /* 0xFC0 */ f32 tMode; /* SetGuardMode */
    /* 0xFC4 */ void *field_0xFC4; /* PostGuardLoad (15) stores CreateXfAct1's act (an ACT1); SetGuardMode, GoalNotice_Update and StartSwAmbSfx read it */
    /* 0xFC8 */ s32 field_0xFC8; /* func_00209098 (GoalIdle_Update passes the guard) */
    /* 0xFCC */ s32 field_0xFCC; /* OnGuardRemove (27) clears it; GoalAnim9E_Activate copies it to its goal when nonzero */
    /* 0xFD0 */ GUARDHEADING heading; /* GrfGuardCustomXps (85) reads its first word; OnGuardAdd, CloneGuard and UpdateGuard pass its address */
    /* 0xFE0 */ struct STEPGUARD *pnext; /* the world list of guards: UpdateJtFocus */
#ifndef __mips__
    struct STEPGUARD *pstepguardPrev; /* host only: the DLE's prev word (retail's is unknown_0xFE4); a host's link is two wide pointers */
#endif
    u8 unknown_0xFE4[0x4];
    /* 0xFE8 */ u32 grf; /* OnGuardAdd (26); func_0017D450, func_0017D6C8 */
    /* 0xFEC */ struct LO *field_0xFEC; /* OnGuardAdd (26) */
    /* 0xFF0 */ f32 animSaved[2]; /* GoalAnim_SetState (a guard goal): [0] the animation's progress (elapsed over length) saved when the
                                     goal stops, [1] the clock then; it resumes at that progress when it starts again at the same clock.
                                     InitGuard and OnGuardRemove (27) set [1] from a constant (was field_0xFF4) */
    /* 0xFF8 */ f32 field_0xFF8; /* AddStepguardHierarchy (23), RemoveStepguardHierarchy (22) */
    /* 0xFFC */ s32 busyGoalCount; /* AddGuardBusyGoal, RemoveGuardBusyGoal */
    /* 0x1000 */ s32 field_0x1000; /* func_0020B590 */
    u8 unknown_0x1004[0xC];

    /* the goal stack: STEP::pgoalstack() (step.h) */
};

/* Class 60 of retail's class table (0x10A0 bytes, factory 0x111868): a guard that looks at the player while the player is in its zone.
   Its own methods: InitZoneGuard (the init, slot 7), PostZoneGuardLoad (post-load, 15), OnZoneGuardAdd (OnAdd, 26); the class's code also
   holds SetZoneGuardLookMode (its look mode), SetZoneGuardScriptCommand (it sets the zone command) and the zone script goal (UpdateZoneScriptBeh,
   SetZoneScriptState). The name comes from that goal (ZONESCRIPTBEH, mpeg_memcard_1ba0b8.cpp). guardview.h has its C view. */
struct ZONEGUARD : STEPGUARD {
    /* 0x1010 */ LO *pvolumeA;       /* UpdateZoneGuard (slot 16): the volume (FVolumeContainsPoint) a guard in sgs 9 looks for other guards in */
    /* 0x1014 */ LO *pvolumeB;       /* UpdateZoneGuard (16): the same in sgs 2 */
    /* 0x1018 */ s32 modeLook;       /* SetZoneGuardLookMode: 0 or 1 */
    /* 0x101C */ f32 tModeLook;      /* SetZoneGuardLookMode: the clock at the last change */
    /* 0x1020 */ void *pasegLook;    /* SetZoneGuardLookMode passes it to ApplyAseg, PostZoneGuardLoad (15) to PeaFindAsegLabel and PredictAsegEffect */
    /* 0x1024 */ BASIC *pasegaLook;  /* SetZoneGuardLookMode: ApplyAseg's out-argument; it retracts and releases it */
    /* 0x1028 */ LO *ploLook;        /* SetZoneGuardLookMode clears it and copies it to goal 0x9E's target */
    /* 0x102C */ struct ACT *hLook;  /* SetZoneGuardLookMode: the look-at act (CreateXfAct1's result, released by ReleaseAct) */
    /* 0x1030 */ struct XF *pxfPredict; /* PostZoneGuardLoad (15) hands it to PredictAsegEffect */
    /* 0x1034 */ struct XF *pxfLook; /* SetZoneGuardLookMode hands it to CreateXfAct1 (its transform argument); PostZoneGuardLoad (15) reads its parent
                                        and matrix (two readers agree: an XF) */
    u8 unknown_0x1038[0x8];
    /* 0x1040 */ QW vecLook;         /* PostZoneGuardLoad (15): the predicted position minus pxfLook's */
    /* 0x1050 */ LO *plo;            /* OnZoneGuardAdd (26) removes it */
    u8 unknown_0x1054[0xC];
    /* 0x1060 */ ANIMREF animrefLook; /* SetZoneScriptState points goal 0x9D's panimref at it; PostZoneGuardLoad (15) sets kind 0 and grf 1 */
    /* 0x1070 */ f32 curve[3];       /* a CLQ (clq.h): UpdateZoneScriptBeh evaluates it in the distance, InitZoneGuard (7) sets it */
    u8 unknown_0x107C[0x4];
    /* 0x1080 */ f32 lowLimit;       /* UpdateZoneScriptBeh clamps to it; InitZoneGuard (7) sets 0.9 */
    /* 0x1084 */ f32 highLimit;      /* the same; 1.2 */
    /* 0x1088 */ f32 reach;          /* UpdateZoneScriptBeh: seconds in state 1 before state 2; InitZoneGuard (7) sets 7 */
    /* 0x108C */ LO *ploCommand;     /* SetZoneGuardScriptCommand sets it before command 15; GoalBrain_SetCommand (command 15) and GoalBrain_FHasZoneCommand read it
                                        (three readers agree: an object, the target of goal 0xAE) */
    /* 0x1090 */ u8 stateScript[0xC]; /* SetZoneScriptState saves/restores the script state here; SetZoneGuardScriptCommand clears it */
};

/* Class 61 of retail's class table (0x1020 bytes, factory 0x1118A8): a guard whose vtable adds slot 90, SetGuardLookAroundPolicy, which switches
   the camera's look-around policy (func_001CBEB0 is its init, FCanSenseStimulusWide its slot 89). RefCallSlot2D0 calls slot 90. */
struct STEPGUARD61 : STEPGUARD {
    virtual void Slot90(int fEnable); /* 90: SetGuardLookAroundPolicy */
    /* 0x1010 */ s32 fPolicyOn;      /* SetGuardLookAroundPolicy (90): the look-around policy is set while it is nonzero */
    u8 unknown_0x1014[0xC];
};

#if defined(__mips__)
SLY2_OFFSET_CHECK(SRC_DAMAGE, ndamage, 0x184);
SLY2_SIZE_CHECK(STEPGUARD, 0x1010);
SLY2_OFFSET_CHECK(STEPGUARD, grfsgs, 0x2C0);
SLY2_OFFSET_CHECK(STEPGUARD, field_0x2E8, 0x2E8);
SLY2_OFFSET_CHECK(STEPGUARD, field_0x2EC, 0x2EC);
SLY2_OFFSET_CHECK(STEPGUARD, phome, 0x2F0);
SLY2_OFFSET_CHECK(STEPGUARD, posHome, 0x300);
SLY2_OFFSET_CHECK(STEPGUARD, radHome, 0x310);
SLY2_OFFSET_CHECK(STEPGUARD, field_0x330, 0x330);
SLY2_OFFSET_CHECK(STEPGUARD, field_0x338, 0x338);
SLY2_OFFSET_CHECK(STEPGUARD, field_0x33C, 0x33C);
SLY2_OFFSET_CHECK(STEPGUARD, field_0x340, 0x340);
SLY2_OFFSET_CHECK(STEPGUARD, phitfx, 0x35C);
SLY2_OFFSET_CHECK(STEPGUARD, field_0xE98, 0xE98);
SLY2_OFFSET_CHECK(STEPGUARD, field_0x344, 0x344);
SLY2_OFFSET_CHECK(STEPGUARD, field_0x360, 0x360);
SLY2_OFFSET_CHECK(STEPGUARD, field_0x390, 0x390);
SLY2_OFFSET_CHECK(STEPGUARD, field_0x3F4, 0x3F4);
SLY2_OFFSET_CHECK(STEPGUARD, field_0x3F8, 0x3F8);
SLY2_OFFSET_CHECK(STEPGUARD, cguardact, 0x484);
SLY2_OFFSET_CHECK(STEPGUARD, prig, 0x494);
SLY2_OFFSET_CHECK(STEPGUARD, pfallcheck, 0x498);
SLY2_OFFSET_CHECK(STEPGUARD, pdamage, 0x49C);
SLY2_OFFSET_CHECK(STEPGUARD, field_0xE68, 0xE68);
SLY2_OFFSET_CHECK(STEPGUARD, field_0xE78, 0xE78);
SLY2_OFFSET_CHECK(STEPGUARD, field_0xE7C, 0xE7C);
SLY2_OFFSET_CHECK(STEPGUARD, field_0xE80, 0xE80);
SLY2_OFFSET_CHECK(STEPGUARD, field_0xE84, 0xE84);
SLY2_OFFSET_CHECK(STEPGUARD, field_0xE88, 0xE88);
SLY2_OFFSET_CHECK(STEPGUARD, psensor, 0xF64);
SLY2_OFFSET_CHECK(STEPGUARD, field_0xFC4, 0xFC4);
SLY2_OFFSET_CHECK(STEPGUARD, heading, 0xFD0);
SLY2_OFFSET_CHECK(STEPGUARD, grf, 0xFE8);
SLY2_OFFSET_CHECK(STEPGUARD, field_0xFEC, 0xFEC);
SLY2_OFFSET_CHECK(STEPGUARD, field_0xFF8, 0xFF8);
SLY2_OFFSET_CHECK(STEPGUARD, fDown, 0x32C);
SLY2_OFFSET_CHECK(STEPGUARD, blocked, 0x3D0);
SLY2_OFFSET_CHECK(STEPGUARD, state, 0x3FC);
SLY2_OFFSET_CHECK(STEPGUARD, tState, 0x400);
SLY2_OFFSET_CHECK(STEPGUARD, aguardact, 0x404);
SLY2_OFFSET_CHECK(STEPGUARD, iguardactCur, 0x488);
SLY2_OFFSET_CHECK(STEPGUARD, fActionDone, 0x48C);
SLY2_OFFSET_CHECK(STEPGUARD, fEnabled, 0x490);
SLY2_OFFSET_CHECK(STEPGUARD, field_0x2CC, 0x2CC);
SLY2_OFFSET_CHECK(STEPGUARD, field_0x2D4, 0x2D4);
SLY2_OFFSET_CHECK(STEPGUARD, scratch, 0x2DC);
SLY2_OFFSET_CHECK(STEPGUARD, field_0x4A4, 0x4A4);
SLY2_OFFSET_CHECK(STEPGUARD, canim, 0x4C0);
SLY2_OFFSET_CHECK(STEPGUARD, aanim, 0x4D0);
SLY2_OFFSET_CHECK(STEPGUARD, sensing, 0xE64);
SLY2_OFFSET_CHECK(STEPGUARD, aoid, 0xEB8);
SLY2_OFFSET_CHECK(STEPGUARD, caoid, 0xED8);
SLY2_OFFSET_CHECK(STEPGUARD, afound, 0xEDC);
SLY2_OFFSET_CHECK(STEPGUARD, cfound, 0xEFC);
SLY2_OFFSET_CHECK(STEPGUARD, paim, 0xF08);
SLY2_OFFSET_CHECK(STEPGUARD, pact, 0xF0C);
SLY2_OFFSET_CHECK(STEPGUARD, field_0xF10, 0xF10);
SLY2_OFFSET_CHECK(STEPGUARD, vecLook, 0xF20);
SLY2_OFFSET_CHECK(STEPGUARD, fFlag, 0xF3C);
SLY2_OFFSET_CHECK(STEPGUARD, field_0xF60, 0xF60);
SLY2_OFFSET_CHECK(STEPGUARD, modePath, 0xF80);
SLY2_OFFSET_CHECK(STEPGUARD, ptargetPath, 0xF84);
SLY2_OFFSET_CHECK(STEPGUARD, sPath, 0xF88);
SLY2_OFFSET_CHECK(STEPGUARD, nPath, 0xF8C);
SLY2_OFFSET_CHECK(STEPGUARD, prefPath, 0xF90);
SLY2_OFFSET_CHECK(STEPGUARD, mode, 0xFBC);
SLY2_OFFSET_CHECK(STEPGUARD, tMode, 0xFC0);
SLY2_OFFSET_CHECK(STEPGUARD, pnext, 0xFE0);
SLY2_OFFSET_CHECK(STEPGUARD, busyGoalCount, 0xFFC);
SLY2_OFFSET_CHECK(STEPGUARD, field_0x1000, 0x1000);
SLY2_OFFSET_CHECK(STEPGUARD, field_0x334, 0x334);
SLY2_OFFSET_CHECK(STEPGUARD, pasega, 0x34C);
SLY2_OFFSET_CHECK(STEPGUARD, field_0x364, 0x364);
SLY2_OFFSET_CHECK(STEPGUARD, field_0x368, 0x368);
SLY2_OFFSET_CHECK(STEPGUARD, field_0x370, 0x370);
SLY2_OFFSET_CHECK(STEPGUARD, field_0x378, 0x378);
SLY2_OFFSET_CHECK(STEPGUARD, field_0x37C, 0x37C);
SLY2_OFFSET_CHECK(STEPGUARD, field_0x380, 0x380);
SLY2_OFFSET_CHECK(STEPGUARD, field_0x388, 0x388);
SLY2_OFFSET_CHECK(STEPGUARD, pbasicAlert, 0x38C);
SLY2_OFFSET_CHECK(STEPGUARD, cignoredClass, 0x3A8);
SLY2_OFFSET_CHECK(STEPGUARD, cclassFilter, 0x3C0);
SLY2_OFFSET_CHECK(STEPGUARD, palert, 0x3CC);
SLY2_OFFSET_CHECK(STEPGUARD, posCopy, 0x4B0);
SLY2_OFFSET_CHECK(STEPGUARD, aarefA, 0x8D0);
SLY2_OFFSET_CHECK(STEPGUARD, aarefB, 0xA70);
SLY2_OFFSET_CHECK(STEPGUARD, aarefC, 0xC10);
SLY2_OFFSET_CHECK(STEPGUARD, field_0xE6C, 0xE6C);
SLY2_OFFSET_CHECK(STEPGUARD, field_0xE70, 0xE70);
SLY2_OFFSET_CHECK(STEPGUARD, paimstate, 0xF00);
SLY2_OFFSET_CHECK(STEPGUARD, tCooldown, 0xF04);
SLY2_OFFSET_CHECK(STEPGUARD, ptargetGoto, 0xF68);
SLY2_OFFSET_CHECK(STEPGUARD, posGoto, 0xF70);
SLY2_OFFSET_CHECK(STEPGUARD, field_0xFC8, 0xFC8);
SLY2_OFFSET_CHECK(STEPGUARD, field_0x4A0, 0x4A0);
SLY2_OFFSET_CHECK(STEPGUARD, field_0xE94, 0xE94);
SLY2_OFFSET_CHECK(STEPGUARD, cploCandidate, 0xF94);
SLY2_OFFSET_CHECK(STEPGUARD, aploCandidate, 0xF98);
SLY2_OFFSET_CHECK(STEPGUARD, cploBlocker, 0xFA8);
SLY2_OFFSET_CHECK(STEPGUARD, aploBlocker, 0xFAC);
SLY2_OFFSET_CHECK(STEPGUARD, field_0xFCC, 0xFCC);
SLY2_OFFSET_CHECK(STEPGUARD, animSaved, 0xFF0);
SLY2_OFFSET_CHECK(STEPGUARD, lmHorizontalDistance, 0x31C);
SLY2_OFFSET_CHECK(STEPGUARD, paseg, 0x348);
SLY2_OFFSET_CHECK(STEPGUARD, grftakCommand9, 0x350);
SLY2_OFFSET_CHECK(STEPGUARD, grftakCommandB, 0x358);
SLY2_OFFSET_CHECK(STEPGUARD, cprize, 0x3D8);
SLY2_OFFSET_CHECK(STEPGUARD, posPrize, 0x3E0);
SLY2_OFFSET_CHECK(STEPGUARD, dPrize, 0x3F0);
SLY2_OFFSET_CHECK(STEPGUARD, phitfxdef, 0xE60);
SLY2_OFFSET_CHECK(STEPGUARD, field_0xE74, 0xE74);
SLY2_OFFSET_CHECK(STEPGUARD, pasegB, 0xE8C);
SLY2_OFFSET_CHECK(STEPGUARD, pasegaB, 0xE90);
SLY2_OFFSET_CHECK(STEPGUARD, field_0xF30, 0xF30);
SLY2_OFFSET_CHECK(STEPGUARD, field_0xF34, 0xF34);
SLY2_SIZE_CHECK(ZONEGUARD, 0x10A0);
SLY2_OFFSET_CHECK(ZONEGUARD, pvolumeA, 0x1010);
SLY2_OFFSET_CHECK(ZONEGUARD, pvolumeB, 0x1014);
SLY2_OFFSET_CHECK(ZONEGUARD, modeLook, 0x1018);
SLY2_OFFSET_CHECK(ZONEGUARD, pasegLook, 0x1020);
SLY2_OFFSET_CHECK(ZONEGUARD, pxfLook, 0x1034);
SLY2_OFFSET_CHECK(ZONEGUARD, vecLook, 0x1040);
SLY2_OFFSET_CHECK(ZONEGUARD, plo, 0x1050);
SLY2_OFFSET_CHECK(ZONEGUARD, animrefLook, 0x1060);
SLY2_OFFSET_CHECK(ZONEGUARD, curve, 0x1070);
SLY2_OFFSET_CHECK(ZONEGUARD, ploCommand, 0x108C);
SLY2_OFFSET_CHECK(ZONEGUARD, stateScript, 0x1090);
SLY2_SIZE_CHECK(STEPGUARD61, 0x1020);
SLY2_OFFSET_CHECK(STEPGUARD61, fPolicyOn, 0x1010);
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
int FCanSetGuardMode(STEPGUARD *guard, int mode);
void SetGuardPrizeState(STEPGUARD *pguard, int state);
void StartGuardQueuedPrize(STEPGUARD *pguard);
int FIsGuardSensing(STEPGUARD *pguard);
}
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void QueueGuardAction(STEPGUARD *pguard, int oid);
}
#endif

#endif
