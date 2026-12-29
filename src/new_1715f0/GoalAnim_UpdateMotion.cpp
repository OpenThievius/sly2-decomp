// SPDX-License-Identifier: GPL-3.0-or-later
#include "vu0inline.h"
#include "ps2inline.h"
#include "sly2.h"
#include "stepguard.h"
#include "goals.h"
#include "goal.h"

extern "C" {
void func_001EEFB8(GOALANIM *pgoal);
void ApplyAnimrefMotion(ANIMREF *ref, STEPGUARD *guard);
struct GUARDHEADING;
void SetGuardHeadingRad(struct GUARDHEADING *pheading, f32 radTarget);
struct LO;
s128 PosLoWorld(LO *plo);
float atan2f(float y, float x);
extern QW g_2a2dd0;

/* In state 0 the guard moves with the animation, otherwise it stands still; it faces its target. */
void GoalAnim_UpdateMotion(GOALANIM *pgoal)
{
    func_001EEFB8(pgoal);
    if (pgoal->state == 0)
        ApplyAnimrefMotion(pgoal->panimref, (STEPGUARD *)pgoal->pstep);
    else
        pgoal->pstep->velGoal = g_2a2dd0;
    if (pgoal->ptarget != 0) {
        QW posTarget = PosLoWorld(pgoal->ptarget);
        QW dir = VectorSub(posTarget, PosLoWorld(pgoal->pstep));
        SetGuardHeadingRad(&((STEPGUARD *)pgoal->pstep)->heading, atan2f(LaneYInGeneralRegister(dir), LaneX(dir)));
    }
}
}
