// SPDX-License-Identifier: GPL-3.0-or-later
#include "pipe.h"
#include "crv.h"
#include "sly2.h"
#include "stepguard.h"
#include "goalb9.h"
#include "clock.h"
#include "smp.h"
struct CRV;
extern "C" int GoalB9_FAtTarget(GOALB9 *);
extern "C" void GoalB9_SetState(GOALB9 *, int);
extern "C" float SWrapCrv(CRV *, float);
extern "C" void GetJtPipeGoalMat__FP2JTP4PIPEfP7MATRIX3(PIPE *ppipe, float s, int fReverse, MATRIX3Q *pmat);
float GSmooth(float, float, float, SMP *, float *);
extern float g_2dfb7c;
/* one tick of the goal: moves the guard along its path at its speed until the target parameter is reached, then faces it along the path */
extern "C" void GoalB9_Update(GOALB9 *goal)
{
    Goal_Update(goal);
    int statePrev;
    do {
        statePrev = goal->state;
        if (statePrev == 0) {
            if (GoalB9_FAtTarget(goal) != 0) {
                GoalB9_SetState(goal, 1);
            } else {
                GOAL_GUARD(goal)->nPath = GOAL_GUARD(goal)->sPath < goal->sCrv;
                if (GOAL_GUARD(goal)->nPath != 0)
                    g_2dfb7c = -((VECTOR *)&GOAL_GUARD(goal)->velGoal)->z;
                else
                    g_2dfb7c = ((VECTOR *)&GOAL_GUARD(goal)->velGoal)->z;
                SMP smp;
                smp.svFast = __builtin_fabsf(g_2dfb7c);
                smp.svSlow = 0;
                smp.dtFast = 0.1f;
                goal->svPath = GSmooth(goal->svPath, g_2dfb7c, g_2dded0.dt, &smp, 0);
                GOAL_GUARD(goal)->sPath = SWrapCrv((CRV *)GOAL_GUARD(goal)->ptargetPath, GOAL_GUARD(goal)->sPath + goal->svPath * g_2dded0.dt);
            }
        }
    } while (goal->state != statePrev);
    STEPGUARD *pguard = GOAL_GUARD(goal);
    GetJtPipeGoalMat__FP2JTP4PIPEfP7MATRIX3((PIPE *)(CRV *)pguard->ptargetPath, pguard->sPath, pguard->nPath, &pguard->matHeading);
}
