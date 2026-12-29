/* SPDX-License-Identifier: GPL-3.0-or-later */
/* STEP, a walking object: class 51 of retail's class table, 0x2C0 bytes, derived from PO (include/po.h). Its vtable adds slots
   82 to 87 and holds InitStep (7), LoadStepFromBrx (14), UpdateStep (16), TranslateStepToPos (29), CloneStep (41),
   AdjustStepNewXp (55), PresetStepAccel (70). Named after those functions and Sly 1's STEP (sly1 include/step.h, CC0). Its fields
   are read by methods of JT (include/jt.h), which derives from it, or by two other readers. C++ only.
   posWorld and posLocal (0x230, 0x240) are quadwords TranslateStepToPos and LoadStepFromBrx store whole; the readers of their z lane
   (func_00141588, FJtLandsWithin, GetJmpLaunchVelocity) and LoadSlyFromBrx, which sets posLocal's lanes one by one, use the VECTOR view
   of the same bytes (vecWorld, vecLocal). */
#ifndef SLY2_STEP_H
#define SLY2_STEP_H
#include "sly2.h"
#include "po.h"
#include "matrix3q.h"
#include "goalstack.h"

struct GEOM;

struct STEP : PO {
    virtual void Slot82(int event, void *ppath, QW pos, QW tangent, QW posWorld); /* 82: AddStepAxisXps, func_00140C30 (JT); SnapJtToPipe passes 7, the PIPE and three quadwords;
                                           AddGuardPathAxisXps (STEPGUARD's path mode) passes 0x22 or 7, the path target and three positions */
    virtual void RetainSmKinds(int n1, int n2);       /* 83: RetainAloSmKinds, JT_RetainSmKinds */
    virtual void ReleaseSmKinds(int n1, int n2);      /* 84: ReleaseAloSmKinds, JT_ReleaseSmKinds */
    virtual int Slot85();               /* 85: GrfStepCustomXps, func_00143C78 (JT), GrfGuardCustomXps (STEPGUARD, returns GrfStepCustomXps's int);
                                           SolveSw's CollectGroupXps tests bit 4 of its result on a kind-0xE contact's object */
    virtual int FLethalHit();           /* 86: func_00205D08, JT_FLethalHit */
    virtual void Slot87(int arg);       /* 87: func_00205D10; NotifyMurrayCarried (Murray) calls it with a flag on the held object */
    /* 0x180 */ f32 uTarget; /* UpdateStep (STEP slot 16) sets it each frame from the heading error */
    u8 unknown_0x184[0xC];
    /* 0x190 */ QW velGoal; /* SetMurrayCarryState, SetMurrayFocusState (two readers) */
    /* 0x1A0 */ f32 uPhase; /* SetBentleyState and SetMurrayCarryState (two readers): the phase tLocal / tLength of the run or carry animation, kept when a state is left and restored on entering the next */
    /* 0x1A4 */ s32 fLock; /* GoalAnim9E_FHandleMessage; UpdateStep switches on it (0 steers toward radHeading, 1 and -1 run at full speed) */
    /* 0x1A8 */ f32 radHeading; /* ChooseJtSweepTarget, UpdateBinocHud (two readers); UpdateStep steers toward it */
    u8 unknown_0x1AC[0x4];
    /* 0x1B0 */ MATRIX3Q matHeading; /* SetStepRadTarget stores the rotation about the up axis; SetGuardHeadingMat (GUARDHEADING) copies one in */
    /* 0x1E0 */ QW velLock; /* while fLock is 1, PresetStepAccel (slot 70) accelerates the linear velocity toward it; CarryThrow_SetState (on the JT)
                               and ApplyAnimrefMotion (on a guard) store it, the first setting fLock to 1 with it */
    /* 0x1F0 */ f32 spinRatio; /* SetStepSpinRatio stores its ratio here (InitStep passes 1) */
    /* 0x1F4 */ f32 smpSpin[3]; /* the smoothing block (an SMP, three floats; sources declare SMP locally, so STEP keeps the floats) of the turn toward
                                   radHeading: SetStepSpinRatio copies it from g_smpStepSpinDefault and scales it, FixStepAngularVelocity passes it to RadSmooth,
                                   PresetStepAccel to AccelSoTowardMatSmooth (the first two scaled by field_0x200); bevy_player_input_from_pad_cm reads
                                   the first. Sly 1's STEP::smpSpin (source:sly1-decomp include/step.h, AGPL-3.0; name only) */
    /* 0x200 */ f32 field_0x200; /* InitStep (STEP slot 7) sets 1.0 */
    /* 0x204 */ s32 field_0x204; /* func_00143C78 (JT slot 85) */
    /* 0x208 */ struct SO *psoSurface; /* the contact it stands on, an XP (xp.h; AdjustStepXps stores it), its side 1 the ground: func_00141588 (JT slot 97), UpdateJtStand */
    /* 0x20C */ f32 tJump; /* UpdateBentleyActive (from UpdateBentley, Bentley slot 16); UpdateStep stores the clock's time here while psoSurface is set */
    /* 0x210 */ f32 zHullLowest; /* CloneStepHullGeom stores the smallest z of pgeomHull's vertices; AdjustStepXpVelocity smooths toward it */
    /* 0x214 */ f32 field_0x214; /* InitStep (STEP slot 7) sets -50 */
    /* 0x218 */ QW *ppos; /* the object's world position (a pointer to a quadword): AttachCrv_GetParam and Pipe_AddLoGrfEntry pass *ppos to the
                             curve search, GetJmpLaunchVelocity reads its z lane, the guard readers (UpdateGuard) copy it */
    /* 0x21C */ QW *pposBumper; /* CloneStepHullGeom points it at the hull vertex it adds field_0x214 above posLocal (ppos at the one at posLocal);
                                   AddStepCustomXps picks ppos or this one. Named after Sly 1's STEP::pposBumper, the word after pposBase */
    /* 0x220 */ f32 field_0x220; /* InitMurray (Murray slot 7) sets 50; InitStep sets 30 */
    u8 unknown_0x224[0xC];
    union {
        /* 0x230 */ QW posWorld;      /* TranslateStepToPos (slot 29) stores posLocal converted to world space */
        /* 0x230 */ VECTOR vecWorld;  /* the same: func_00141588 (JT slot 97) and GetJmpLaunchVelocity read its z */
    };
    union {
        /* 0x240 */ QW posLocal;      /* LoadStepFromBrx (slot 14) stores it, TranslateStepToPos reads it */
        /* 0x240 */ VECTOR vecLocal;  /* the same: LoadSlyFromBrx (Sly slot 14) sets it to (0, 0, -75); func_00141588 and FJtLandsWithin read its z */
    };
    u8 unknown_0x250[0x8];
    /* 0x258 */ struct GEOM *pgeomHull; /* CloneStepHullGeom takes the next of SO::ageom for it and clones the hull into it; AdjustStepNewXp,
                                           AddStepCustomXps (PxpAdd's shape), UpdateStepPhys read it */
    /* 0x25C */ struct GEOM *field_0x25C; /* UpdateStepPhys: when it and pgeomHull are both set, smooths its vertices into pgeomHull's frame
                                             (reads its pxf, cfixed and vertex block as for pgeomHull) */
    /* 0x260 */ f32 field_0x260; /* PostGuardLoad (GUARD slot 15) */
    /* 0x264 */ s32 keyHull; /* PostStepLoad: key of the hull geometry (-1 = none) */
    /* 0x268 */ void *pasegDefault; /* the fallback of SetMurrayAnimBase and func_00135D80 (slot 90 of Murray and Bentley); PostStepLoad stores the hull geometry PpartFindAlo returns here */
    /* 0x26C */ struct GOALSTACK goalstack; /* the goal stack (goalstack.h): InitStep and CloneStep give it its owner, PostStepLoad allocates its goals;
                                              GoalStack_Clear, GoalStack_PgoalFind, GoalStack_Update and GoalStack_HandleMessage take its address,
                                              for a guard (OnGuardAdd, UpdateGuard) and for the player (UpdateJt, RemoveJt) */
    /* 0x294 */ void *pcrv; /* GoalAlertStand_SetState, GoalGoto_SetState */
    /* 0x298 */ s32 fInvulnerable; /* FIsGuardInvulnerable (a guard) and ZapFInvulnerable (the JT) return true while it is set (two readers) */
    /* 0x29C */ s32 fNoDamage; /* ZapTakeDamage: a hit takes no health while it is set (one reader) */
    u8 unknown_0x2A0[0x20];
    struct GOALSTACK *pgoalstack() { return &goalstack; }
};

#if defined(__mips__)
SLY2_SIZE_CHECK(STEP, 0x2C0);
SLY2_OFFSET_CHECK(STEP, velGoal, 0x190);
SLY2_OFFSET_CHECK(STEP, uPhase, 0x1A0);
SLY2_OFFSET_CHECK(STEP, radHeading, 0x1A8);
SLY2_OFFSET_CHECK(STEP, matHeading, 0x1B0);
SLY2_OFFSET_CHECK(STEP, field_0x204, 0x204);
SLY2_OFFSET_CHECK(STEP, psoSurface, 0x208);
SLY2_OFFSET_CHECK(STEP, tJump, 0x20C);
SLY2_OFFSET_CHECK(STEP, field_0x220, 0x220);
SLY2_OFFSET_CHECK(STEP, ppos, 0x218);
SLY2_OFFSET_CHECK(STEP, posWorld, 0x230);
SLY2_OFFSET_CHECK(STEP, posLocal, 0x240);
SLY2_OFFSET_CHECK(STEP, vecLocal, 0x240);
SLY2_OFFSET_CHECK(STEP, uTarget, 0x180);
SLY2_OFFSET_CHECK(STEP, field_0x200, 0x200);
SLY2_OFFSET_CHECK(STEP, field_0x214, 0x214);
SLY2_OFFSET_CHECK(STEP, field_0x260, 0x260);
SLY2_OFFSET_CHECK(STEP, pasegDefault, 0x268);
SLY2_OFFSET_CHECK(STEP, goalstack, 0x26C);
SLY2_OFFSET_CHECK(STEP, velLock, 0x1E0);
SLY2_OFFSET_CHECK(STEP, spinRatio, 0x1F0);
SLY2_OFFSET_CHECK(STEP, smpSpin, 0x1F4);
SLY2_OFFSET_CHECK(STEP, zHullLowest, 0x210);
SLY2_OFFSET_CHECK(STEP, pposBumper, 0x21C);
SLY2_OFFSET_CHECK(STEP, pgeomHull, 0x258);
SLY2_OFFSET_CHECK(STEP, field_0x25C, 0x25C);
SLY2_OFFSET_CHECK(STEP, fInvulnerable, 0x298);
SLY2_OFFSET_CHECK(STEP, fLock, 0x1A4);
SLY2_OFFSET_CHECK(STEP, pcrv, 0x294);
#endif
#endif
