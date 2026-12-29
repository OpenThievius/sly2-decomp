// SPDX-License-Identifier: GPL-3.0-or-later
#include "goals.h"
#include "stepguard.h"
#include "clock.h"
#include "sly2.h"
#include "vu0inline.h"
#include "ps2inline.h"

extern "C" {
s32 FGoalAnimDone(struct GOALANIM *goal);
struct LO;
s128 PosLoWorld(LO *plo);
void GoalFlee_PickFleePoint(GOALFLEE *);
void GoalFlee_SetState(GOALFLEE *, int);
int Goal_FHasActiveLinked(GOAL *);
int FIsGuardFleeClass(STEPGUARD *, void *);
float GRandGuardFleeDuration(void *pguard);
int func_00209098(STEPGUARD *);
extern const float RO_002BE760;
extern const float RO_002BE764;
extern const float RO_002BE768;
}

extern "C" void GoalFlee_Update(GOALFLEE *pgoal)
{
    Goal_Update(pgoal);
    for (;;) {
        int statePrevious = pgoal->state;
        if (Goal_FHasActiveLinked(pgoal) != 0)
            break;
        switch (pgoal->state) {
        case 0:
            if (FGoalAnimDone((struct GOALANIM *)pgoal->pgoalChild) != 0)
                GoalFlee_SetState(pgoal, 1);
            break;
        case 1:
            if (func_00209098((STEPGUARD *)pgoal->pstep) != 0) {
                GoalFlee_SetState(pgoal, 2);
            } else {
                float dt = g_2dded0.dt;
                pgoal->field_0x40 -= dt;
                if (pgoal->field_0x40 <= 0.0f) {
                    void *palert = ((STEPGUARD *)pgoal->pstep)->Slot88();
                    if (palert == pgoal->ptarget && FIsGuardFleeClass((STEPGUARD *)pgoal->pstep, palert) != 0)
                        pgoal->field_0x40 = GRandGuardFleeDuration((STEPGUARD *)pgoal->pstep);
                    else
                        GoalFlee_SetState(pgoal, -1);
                }
            }
            break;
        case 2:
            if (func_00209098((STEPGUARD *)pgoal->pstep) == 0)
                GoalFlee_SetState(pgoal, 1);
            break;
        }
        if (pgoal->state == statePrevious)
            break;
    }
    if (pgoal->state != 1)
        return;
    GOALGOTO *pgoto = (GOALGOTO *)pgoal->pgoalChild;
    if (g_2dded0.t - pgoal->tTarget > RO_002BE760) {
        int fPick = 0;
        QW posTarget = PosGoalTarget(&pgoto->target, PosLoWorld(pgoal->pstep));
        if (LaneX(SqrtX(SquaredLengthXy(VectorSub(PosLoWorld(pgoal->pstep), posTarget)))) < RO_002BE764) {
            fPick = 1;
        } else {
            QW posSelf = PosLoWorld(pgoal->pstep);
            if (LaneX(SqrtX(SquaredLengthXy(VectorSub(posSelf, PosLoWorld(pgoal->ptarget))))) < RO_002BE768)
                fPick = 1;
        }
        if (fPick)
            GoalFlee_PickFleePoint(pgoal);
    }
}
