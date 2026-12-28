// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
#include "crv.h"
struct CONSTR;
extern "C" CONSTR B_003DD020;
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" void FindCrvClosestPointFromS(CRV *pcrv, QW pos, float s, CONSTR *pconstr, QW *pposClosest, QW *pnormTangentClosest, float *pu, float *ps);
extern "C" void FindCrvClosestPointAll(CRV *pcrv, QW pos, CONSTR *pconstr, QW *pposClosest, QW *pnormTangentClosest, float *pu, float *ps);
extern "C" f32 SMinCrv(struct CRV *crv);
extern "C" f32 SMaxCrv(struct CRV *crv);
extern "C" void GetPathPosFromS(struct CRV *pcrv, QW *ppos, QW *pnormTangent, f32 s);
extern "C" void GoalFollowCrv_SetCrv(GOALFOLLOWCRV *goal, CRV *crv, int reverse)
{
    goal->reverse = reverse;
    goal->pcrv = crv;
    if (goal->sHint >= 0.0f) {
        FindCrvClosestPointFromS(crv, PosLoWorld(goal->pstep), goal->sHint, &B_003DD020, 0, 0, 0, &goal->s);
        goal->sHint = -1.0f;
    } else {
        FindCrvClosestPointAll(crv, PosLoWorld(goal->pstep), &B_003DD020, 0, 0, 0, &goal->s);
    }
    if (crv->closed != 0) {
        goal->open = 0;
        return;
    }
    goal->open = 1;
    if (goal->reverse != 0)
        goal->sEnd = SMinCrv(crv);
    else
        goal->sEnd = SMaxCrv(crv);
    GetPathPosFromS(crv, &goal->posEnd, 0, goal->sEnd);
}
