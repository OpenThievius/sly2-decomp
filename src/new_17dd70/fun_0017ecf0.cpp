#include "sly2.h"
#include "goal.h"
#include "crv.h"
#include "goals.h"
extern float D_FLT_002BE7BC;
extern float D_FLT_002BE7C0;
extern float D_FLT_002BE7C4;
extern "C" {
int FIsBasicDerivedFrom(void *, int);
f32 SMinCrv(struct CRV *crv);
f32 SMaxCrv(struct CRV *crv);
float SWrapCrv(CRV *crv, float s);
void UpdateCrvExcludedRanges(CRVEX *pranges);
float *PgFindCrvExcludedRange(void *, float);
void GetPathPosFromS(struct CRV *pcrv, QW *ppos, QW *pnormTangent, f32 s);
void func_002562A8(GOALTARGET *);
void SetGoalTarget(void *, GOALTARGET *);
}
extern "C" void func_0017ECF0(GOALFOLLOWCURVE *pgoal, int force)
{
    float ds;
    if (FIsBasicDerivedFrom(pgoal->pstep, 0x3A) != 0)
        ds = D_FLT_002BE7BC;
    else
        ds = D_FLT_002BE7C0;
    if (pgoal->fForward == 0)
        ds = -ds;
    float sNew = pgoal->s + ds;
    if (((CRVRANGES *)pgoal->pcrv)->closed == 0) {
        float sMin = SMinCrv((CRVRANGES *)pgoal->pcrv);
        float sMax = SMaxCrv((CRVRANGES *)pgoal->pcrv);
        if (sNew < sMin)
            sNew = sMin;
        else if (sNew > sMax)
            sNew = sMax;
    } else {
        sNew = SWrapCrv((CRVRANGES *)pgoal->pcrv, sNew);
    }
    if (pgoal->field_0x58 == 0) {
        UpdateCrvExcludedRanges(((CRVRANGES *)pgoal->pcrv)->ranges);
        float *range = PgFindCrvExcludedRange(((CRVRANGES *)pgoal->pcrv)->ranges, sNew);
        if (range != 0) {
            float sEdge;
            if (pgoal->fForward != 0)
                sEdge = range[1];
            else
                sEdge = range[0];
            sNew = SWrapCrv((CRVRANGES *)pgoal->pcrv, sEdge);
        }
    }
    if (force == 0 && __builtin_fabsf(pgoal->s - sNew) < D_FLT_002BE7C4)
        return;
    pgoal->s = sNew;
    GetPathPosFromS((CRVRANGES *)pgoal->pcrv, &pgoal->pos, 0, sNew);
    GOAL *pgoalChild = pgoal->pgoalChild;
    GOALTARGET target;
    func_002562A8(&target);
    target.pos = pgoal->pos;
    SetGoalTarget(pgoalChild, &target);
}
