// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "step.h"
#include "phys.h"
#include "crv.h"
#include "goal.h"
#include "link.h"
#include "goals.h"
extern "C" QW PosLoWorld(STEP *);
extern "C" int FFindPathzoneCrv(void *, QW, QW, CRV *);
extern "C" void MeasureCrv(CRV *);
extern "C" void GoalFollowCrv_SetCrv(GOALFOLLOWCRV *, CRV *, int);

void GoalGotoPos_SetPos(GOALGOTOPOS *goal, QW posGoal)
{
    goal->posGoal = posGoal;
    if (goal->pgoalChild == 0)
        return;
    STEP *step = goal->pstep;
    CRV *crv = (CRV *)step->pcrv;
    LINK *pz = 0;
    if (step->pphys)
        pz = step->pphys->plink;
    void *zone = 0;
    if (pz)
        zone = pz->zone;
    QW posOwner = PosLoWorld(step);
    if (zone == 0 || goal->fSimple != 0) {
        crv->ccv = 2;
        QW *nodes = crv->apos;
        nodes[0] = posOwner;
        crv->apos[1] = goal->posGoal;
        MeasureCrv(crv);
    } else {
        FFindPathzoneCrv(zone, posOwner, goal->posGoal, crv);
    }
    GoalFollowCrv_SetCrv((GOALFOLLOWCRV *)goal->pgoalChild, crv, 0);
}
