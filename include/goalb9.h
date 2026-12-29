/* SPDX-License-Identifier: GPL-3.0-or-later */
/* 0xB9 (185), no recovered name: the goal that runs the guard's sgs 0x27 (a GoalB8 beside it keeps the same four fields).
   Init GoalB9_Init, Activate GoalB9_Activate, Deactivate GoalB9_Deactivate, SetState GoalB9_SetState, GoalB9_SetTarget (turns it toward
   the guard's path end). Layout from those methods; the size is not measured. */
#ifndef SLY2_GOALB9_H
#define SLY2_GOALB9_H
#include "goals.h"

#define GOALB9_FIELDS \
    /* 0x30 */ s32 state;           /* GoalB9_Init writes -1; GoalB9_SetState (SetState) */ \
    /* 0x34 */ f32 tState;          /* GoalB9_SetState: the clock at the last state change */ \
    /* 0x38 */ f32 sCrv;            /* GoalB9_SetTarget stores SMaxCrv or SMinCrv of the guard's path here */ \
    /* 0x3C */ f32 svPath;          /* the speed along the path, smoothed: GoalB9_Update; GoalB9_SetState clears it in state 1 */
GOAL_CLASS(GOALB9, GOAL, GOALB9_FIELDS)
#endif
