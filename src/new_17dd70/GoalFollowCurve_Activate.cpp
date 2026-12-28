// SPDX-License-Identifier: GPL-3.0-or-later
#include "goals.h"
#include "sly2.h"
extern "C" void Goal_Activate(GOAL *pgoal);
extern "C" s128 PosLoWorld(LO *plo);
extern "C" char B_003DD020;
struct CONSTR;
extern "C" void FindCrvClosestPointFromS(CRV *pcrv, QW pos, float s, CONSTR *pconstr, QW *pposClosest, QW *pnormTangentClosest, float *pu, float *ps);
extern "C" void FindCrvClosestPointAll(CRV *pcrv, QW pos, CONSTR *pconstr, QW *pposClosest, QW *pnormTangentClosest, float *pu, float *ps);
extern "C" struct GOAL *PushStepGoal(struct STEP *pstep, s32 type);
extern "C" void GoalFollowCurve_Advance(GOALFOLLOWCURVE *, int);
extern "C" void GoalFollowCurve_Activate(GOALFOLLOWCURVE *pgoal)
{
    Goal_Activate(pgoal);
    QW posGuard;
    if (pgoal->s >= 0.0f) {
        posGuard = PosLoWorld((LO *)pgoal->pstep);
        FindCrvClosestPointFromS((CRV *)pgoal->pcrv, posGuard, pgoal->s, (CONSTR *)&B_003DD020, &pgoal->pos, 0, 0, &pgoal->s);
    } else {
        posGuard = PosLoWorld((LO *)pgoal->pstep);
        FindCrvClosestPointAll((CRV *)pgoal->pcrv, posGuard, (CONSTR *)&B_003DD020, &pgoal->pos, 0, 0, &pgoal->s);
    }
    GOALGOTO *pgoto = (GOALGOTO *)PushStepGoal(pgoal->pstep, GOALCID_Goto);
    pgoto->ptarget = pgoal->poidOther;
    pgoto->field_0xAC = pgoal->field_0x54;
    pgoto->fStraight = pgoal->field_0x58;
    GoalFollowCurve_Advance(pgoal, 1);
    pgoto->Activate();
}
