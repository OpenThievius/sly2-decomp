/* SPDX-License-Identifier: GPL-3.0-or-later */
/* GOALSTACK, the goal stack embedded in STEP at 0x26C (include/step.h, STEP::goalstack): its own header so that step.h can
   embed it without goals.h's classes; goals.h includes it. C and C++. */
#ifndef SLY2_GOALSTACK_H
#define SLY2_GOALSTACK_H
#include "types.h"

struct STEP;
struct GOAL;

struct GOALSTACK {
    /* 0x0 */ struct STEP *pstep;       /* its owner: GoalStack_Init and GoalStack_InitClone (from InitStep and CloneStep) store the STEP here */
    /* 0x4 */ s32 count;                /* GoalStack_PgoalFind loops over it, GoalStack_Clear tests it, UpdateJt reads it */
    /* 0x8 */ struct GOAL *apgoal[8];   /* GoalStack_AllocGoals allocates all eight; GoalStack_PgoalFind, GoalStack_Clear (the first) */
};

#if defined(__mips__)
typedef char check_GOALSTACK_size[(sizeof(struct GOALSTACK) == 0x28) ? 1 : -1];
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void GoalStack_Update(GOALSTACK *stack);
}
#endif

#endif
