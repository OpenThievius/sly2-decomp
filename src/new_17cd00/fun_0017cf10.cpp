// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
#include "goalb9.h"
#include "clock.h"
struct CRV;
struct SMP { float a, b, c, d; }; /* the smoothing block GSmooth reads */
extern "C" void func_001EEF98(GOALB9 *);
extern "C" int func_0017D188(GOALB9 *);
extern "C" void func_0017D058(GOALB9 *, int);
extern "C" float SWrapCrv(CRV *, float);
/* the curve parameter comes before the direction: this caller loads f12 before a1, the other matched callers fit either order */
extern "C" void GetJtPipeGoalMat__FP2JTP4PIPEfP7MATRIX3(CRV *pcrv, float s, int fReverse, MATRIX3Q *pmat);
float GSmooth(float, float, float, SMP *, float *);
extern float g_2dfb7c;
/* one tick of the goal: moves the guard along its path at its speed until the target parameter is reached, then faces it along the path */
extern "C" void func_0017CF10(GOALB9 *goal)
{
    func_001EEF98(goal);
    int old;
    do {
        old = goal->state;
        if (old == 0) {
            if (func_0017D188(goal) != 0) {
                func_0017D058(goal, 1);
            } else {
                GOAL_GUARD(goal)->nPath = GOAL_GUARD(goal)->sPath < goal->sCrv;
                if (GOAL_GUARD(goal)->nPath != 0)
                    g_2dfb7c = -((VECTOR *)&GOAL_GUARD(goal)->velGoal)->z;
                else
                    g_2dfb7c = ((VECTOR *)&GOAL_GUARD(goal)->velGoal)->z;
                SMP smp;
                smp.a = __builtin_fabsf(g_2dfb7c);
                smp.b = 0;
                smp.c = 0.1f;
                *(f32 *)&goal->field_0x3C = GSmooth(*(f32 *)&goal->field_0x3C, g_2dfb7c, g_2dded0.dt, &smp, 0);
                GOAL_GUARD(goal)->sPath = SWrapCrv((CRV *)GOAL_GUARD(goal)->ptargetPath, GOAL_GUARD(goal)->sPath + *(f32 *)&goal->field_0x3C * g_2dded0.dt);
            }
        }
    } while (goal->state != old);
    STEPGUARD *pguard = GOAL_GUARD(goal);
    GetJtPipeGoalMat__FP2JTP4PIPEfP7MATRIX3((CRV *)pguard->ptargetPath, pguard->sPath, pguard->nPath, &pguard->matHeading);
}
