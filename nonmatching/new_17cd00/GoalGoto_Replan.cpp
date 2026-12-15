// SPDX-License-Identifier: GPL-3.0-or-later
#include "goals.h"
#include "stepguard.h"
#include "phys.h"
#include "link.h"
#include "pathzone.h"
#include "crv.h"
#include "sw.h"
#include "clock.h"
#include "vu0inline.h"
extern "C" {
extern SW B_003DD490;
int func_001EF0A8(GOALGOTO *);
void GoalGoto_SetState(GOALGOTO *, int);
void func_0017D8A8(GOALGOTO *);
void func_002562A8(GOALTARGET *);
QW PosLoWorld(void *);
QW func_001C1EC0(void *, QW);
void ClosestPointOnSegment(QW, QW, QW, QW *, float *, float *);
int FFindPathzoneCrv(PATHZONE *, QW, QW, CRV *);
void MeasureCrv(CRV *);
}
extern "C" void GoalGoto_Replan(GOALGOTO *goal)
{
    if (goal->state == -1)
        return;
    if (!(((STEPGUARD *)goal->pstep)->grf & 2))
        return;
    if (func_001EF0A8(goal))
        return;
    GoalGoto_SetState(goal, 0);
    func_0017D8A8(goal);
    GOALTARGET saved;
    func_002562A8(&saved);
    saved = goal->targetResolved;
    int state;
    if (!goal->cpzlink) {
        state = 1;
    } else {
        PZLINK *link = goal->apzlink[0];
        QW owner = PosLoWorld(goal->pstep);
        QW a = func_001C1EC0(&link->atarget[0], owner);
        QW b = func_001C1EC0(&link->atarget[1], owner);
        QW closest;
        float u;
        ClosestPointOnSegment(owner, a, b, &closest, &u, 0);
        state = 2;
        if (u > 0 && u < 1 && LaneXMoved(SqrtX(SquaredLengthXy(VectorSub(closest, owner)))) < 50.0f) {
            float dz = ((VECTOR *)&closest)->z - ((VECTOR *)&owner)->z;
            if (__builtin_fabsf(dz) < 300.0f)
                state = 3;
        }
    }
    if (state < 3) {
        CRV *curve = (CRV *)goal->pstep->pcrv;
        QW from = PosLoWorld(goal->pstep);
        QW to = func_001C1EC0(&saved, from);
        if (goal->fStraight) {
            curve->ccv = 2;
            curve->apos[0] = from;
            curve->apos[1] = to;
            MeasureCrv(curve);
        } else {
            PHYS *phys = goal->pstep->pphys;
            LINK *region = phys ? phys->plink : 0;
            PATHZONE *zone = region ? region->zone : 0;
            if (!FFindPathzoneCrv(zone, from, to, curve)) {
                state = 5;
                goal->targetSnap = saved;
            }
        }
    }

    GoalGoto_SetState(goal, state);
    goal->field_0xA0 = g_2dded0.t;
    goal->field_0xA4 = B_003DD490.ppzgraph->stamp;
}
