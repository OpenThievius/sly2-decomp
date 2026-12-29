/* SPDX-License-Identifier: GPL-3.0-or-later */
/* GOAL, one step of an actor's behaviour: class 155 of retail's class table, 0x30 bytes, derived from the root BASIC
   (include/lo.h), the other branch beside LO. Its vtable (0x2D9480) adds slots 7 to 14; about fifty classes derive from it
   (156 GoalBrain, 157 GoalAnim, 160 GoalHit and others, 0x30 to 0xE0 bytes). The slots are named after what the subclasses put
   there (GoalBrain_Init, GoalHit_Activate, Goal_Deactivate, GoalBrain_Update, Goal_FHandleMessage, Goal_FillVjoy). A field here
   is read or set by one of GOAL's own methods or by two other readers that agree. C++ only. */
#ifndef SLY2_GOAL_H
#define SLY2_GOAL_H
#include "lo.h"

struct STEP;
struct JOY;

struct GOAL : BASIC {
    virtual void Init();                /*  7: Goal_Init (empty); GoalBrain_Init */
    virtual void Activate();            /*  8: Goal_Activate (empty); GoalBrain_Activate, GoalHit_Activate */
    virtual void Deactivate();          /*  9: Goal_Deactivate */
    virtual void Update();              /* 10: Goal_Update (empty); GoalBrain_Update, GoalHit_Update */
    virtual void Slot11();              /* 11: func_001EEFB8 (empty) */
    virtual void Slot12();              /* 12: func_001EEFA0 */
    virtual int FHandleMessage(int arg1, int arg2);      /* 13: Goal_FHandleMessage; GoalStack_HandleMessage calls it with two ints */
    virtual void FillVjoy(struct JOY *pjoy); /* 14: Goal_FillVjoy; UpdateJt calls the top goal's with the player's controller */
    /* 0x10 */ struct STEP *pstep;      /* the actor: Goal_FillVjoy (14) reads its heading (STEP 0x1A8), func_001EEFA0 (12) its 0x204 */
    /* 0x14 */ struct GOAL *plink;   /* the goals this one counts itself into while it is active, each linked through its own plink:
                                       Goal_MarkActive and Goal_MarkInactive walk the chain (two readers that agree). The nodes are goals: their
                                       link is GOAL's 0x14 and their count GOAL's 0x20 (cActiveLinked) */
    /* 0x18 */ struct GOAL *pgoalChild; /* Goal_Deactivate (9) pops it; GoalGotoPos_SetPos and others read it */
    /* 0x1C */ s32 fActive;             /* Goal_MarkActive sets it (once), Goal_MarkInactive clears it */
    /* 0x20 */ s32 cActiveLinked;     /* how many active goals count themselves into this one: Goal_MarkActive adds 1 along the plink chain,
                                       Goal_MarkInactive subtracts 1; Goal_FHasActiveLinked tests it (> 0), called on the goal itself by the subclasses'
                                       Update methods right after GOAL's (Goal_Update) */
    u8 unknown_0x24[0xC];
};

#if defined(__mips__)
SLY2_SIZE_CHECK(GOAL, 0x30);
SLY2_OFFSET_CHECK(GOAL, pstep, 0x10);
SLY2_OFFSET_CHECK(GOAL, pgoalChild, 0x18);
SLY2_OFFSET_CHECK(GOAL, plink, 0x14);
SLY2_OFFSET_CHECK(GOAL, cActiveLinked, 0x20);
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void Goal_Pop(GOAL **ppgoal);
void Goal_Update(GOAL *pgoal); /* GOAL's Update, which does nothing: subclasses' Update methods call it first */
}
#endif

#endif
