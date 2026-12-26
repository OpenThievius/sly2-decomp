// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "stepguard.h"
#include "phys.h"
#include "crv.h"
#include "goal.h"
#include "link.h"
#include "goals.h"
extern "C" void func_001EEF98(GOALB3 *);
extern "C" float GetAlertPan(ALERT *);
extern "C" QW PosLoWorld(void *);
extern "C" void ConvertOffsetToCylindrical(QW, float *, float *, float *);
extern "C" float RadNormalize__Ff(float);
extern "C" int FCheckLm__FP2LMf(void *, float);
extern "C" QW func_0017BFF8(GOALB3 *, void *, QW, float);
extern "C" int FFindPathzoneCrv(void *, QW, QW, CRV *);
extern "C" void GoalFollowCrv_SetCrv(GOALFOLLOWCRV *, CRV *, int);
extern "C" const float D_FLT_002BE748;
extern "C" void func_0017C3E8(GOALB3 *goal)
{
    func_001EEF98(goal);
    if (goal->state == 0)
        return;
    STEPGUARD *jt = (STEPGUARD *)goal->pstep;
    CRV *crv = (CRV *)jt->pcrv;
    LINK *pz = 0;
    if (jt->pphys)
        pz = jt->pphys->plink;
    void *zone = 0;
    if (pz)
        zone = pz->zone;
    ALERT *alert = jt->palert;
    void *palo = alert->palo;
    float pan = GetAlertPan(alert);
    QW posAlert = PosLoWorld(palo);
    GOALFOLLOWCRV *child = (GOALFOLLOWCRV *)goal->pgoalChild;
    float angles[2];
    if (D_FLT_002BE748 < child->distCurve)
        goto replan;
    {
        QW vec = VectorSub(crv->apos[crv->ccv - 1], posAlert);
        ConvertOffsetToCylindrical(vec, &angles[0], &angles[1], 0);
        float offset = RadNormalize__Ff(angles[0] - pan);
        if (alert->radCone < __builtin_fabsf(offset))
            goto replan;
        if (FCheckLm__FP2LMf(&((STEPGUARD *)goal->pstep)->lm, angles[1]))
            return;
    }
replan:
    QW posGuard = PosLoWorld(((STEPGUARD *)goal->pstep));
    QW posStand = func_0017BFF8(goal, zone, posAlert, pan);
    FFindPathzoneCrv(zone, posGuard, posStand, crv);
    GoalFollowCrv_SetCrv(child, crv, 0);
}
