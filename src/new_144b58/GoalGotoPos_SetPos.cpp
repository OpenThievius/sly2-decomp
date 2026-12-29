// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "step.h"
#include "phys.h"
#include "crv.h"
#include "goal.h"
#include "link.h"
#include "goals.h"
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" int FFindPathzoneCrv(PATHZONE *ppathzone, QW posFrom, QW posTo, CRV *pcrv);
extern "C" void MeasureCrv(CRV *);
extern "C" void GoalFollowCrv_SetCrv(GOALFOLLOWCRV *, CRV *, int);

extern "C" void GoalGotoPos_SetPos(GOALGOTOPOS *pgoal, QW posGoal)
{
    pgoal->posGoal = posGoal;
    if (pgoal->pgoalChild == 0)
        return;
    STEP *pstep = pgoal->pstep;
    CRV *pcrv = (CRV *)pstep->pcrv;
    LINK *plink = 0;
    if (pstep->pphys)
        plink = pstep->pphys->plink;
    PATHZONE *zone = 0;
    if (plink)
        zone = plink->zone;
    QW posSelf = PosLoWorld(pstep);
    if (zone == 0 || pgoal->fSimple != 0) {
        pcrv->ccv = 2;
        pcrv->apos[0] = posSelf;
        pcrv->apos[1] = pgoal->posGoal;
        MeasureCrv(pcrv);
    } else {
        FFindPathzoneCrv(zone, posSelf, pgoal->posGoal, pcrv);
    }
    GoalFollowCrv_SetCrv((GOALFOLLOWCRV *)pgoal->pgoalChild, pcrv, 0);
}
