// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "stepguard.h"
#include "phys.h"
#include "crv.h"
#include "goal.h"
#include "link.h"
#include "goals.h"
#include "guard.h"
#include "util_splice_bif_api.h"
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" float RadNormalize__Ff(float);
struct LM;
extern "C" s32 FCheckLm__FP2LMf(LM *range, f32 value);
extern "C" QW GoalAlertStand_PosFindStand(GOAL *pgoal, PATHZONE *ppathzone, QW posTarget, float radHeading);
extern "C" int FFindPathzoneCrv(PATHZONE *ppathzone, QW posFrom, QW posTo, CRV *pcrv);
extern "C" void GoalFollowCrv_SetCrv(GOALFOLLOWCRV *, CRV *, int);
extern "C" const float D_FLT_002BE748;
extern "C" void GoalAlertStand_Update(GOALB3 *pgoal)
{
    Goal_Update(pgoal);
    if (pgoal->state == 0)
        return;
    STEPGUARD *pguard = (STEPGUARD *)pgoal->pstep;
    CRV *pcrv = (CRV *)pguard->pcrv;
    LINK *plink = 0;
    if (pguard->pphys)
        plink = pguard->pphys->plink;
    void *zone = 0;
    if (plink)
        zone = plink->zone;
    ALERT *palert = pguard->palert;
    void *palo = palert->palo;
    float pan = GetAlertPan(palert);
    QW posAlert = PosLoWorld((LO *)palo);
    GOALFOLLOWCRV *pgoalFollow = (GOALFOLLOWCRV *)pgoal->pgoalChild;
    float angles[2];
    if (D_FLT_002BE748 < pgoalFollow->distCurve)
        goto replan;
    {
        QW offset = VectorSub(pcrv->apos[pcrv->ccv - 1], posAlert);
        ConvertOffsetToCylindrical(offset, &angles[0], &angles[1], 0);
        float offsetYaw = RadNormalize__Ff(angles[0] - pan);
        if (palert->radCone < __builtin_fabsf(offsetYaw))
            goto replan;
        if (FCheckLm__FP2LMf(&((STEPGUARD *)pgoal->pstep)->lm, angles[1]))
            return;
    }
replan:
    QW posGuard = PosLoWorld((STEPGUARD *)pgoal->pstep);
    QW posStand = GoalAlertStand_PosFindStand(pgoal, (PATHZONE *)zone, posAlert, pan);
    FFindPathzoneCrv((PATHZONE *)zone, posGuard, posStand, pcrv);
    GoalFollowCrv_SetCrv(pgoalFollow, pcrv, 0);
}
