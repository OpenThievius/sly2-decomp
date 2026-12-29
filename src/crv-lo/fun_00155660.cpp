// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "goalpost.h"

struct GOAL;
extern "C" s32 Goal_FHasActiveLinked(GOAL *goal);
extern "C" void GoalPostRun_SetState(GOALPOSTRUN *, int);
struct LO;
extern "C" s128 PosLoWorld(LO *plo);

extern "C" void GoalPostRun_Update(GOALPOSTRUN *pgoal)
{
    Goal_Update(pgoal);
    int stateOld;
    while (!Goal_FHasActiveLinked(pgoal)) {
        stateOld = pgoal->state;
        if (stateOld == 0) {
            GOALB3 *pgoalChild = (GOALB3 *)pgoal->pgoalChild;
            QW posGuard = PosLoWorld(pgoal->pstep);
            QW posTarget = PosLoWorld(pgoal->ptarget);
            QW dpos = VectorSub(posGuard, posTarget);
            float sXy = LaneX(SqrtX(DotProductXy(dpos, dpos)));
            int fReached = 0;
            if (sXy < 850.0f) {
                float dz = LaneZInGeneralRegister(dpos);
                if (__builtin_fabsf(dz) < 400.0f) {
                    if (pgoalChild->state)
                        fReached = 1;
                }
            }
            if (fReached)
                GoalPostRun_SetState(pgoal, 1);
        }
        if (pgoal->state == stateOld)
            return;
    }
}
