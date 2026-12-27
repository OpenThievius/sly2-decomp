// SPDX-License-Identifier: GPL-3.0-or-later
#include "goals.h"
#include "stepguard.h"
#include "phys.h"
#include "link.h"
#include "pathzone.h"
#include "crv.h"
#include "sw.h"
#include "clock.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" {
extern SW B_003DD490;
s32 func_001EF0A8(GOAL *goal);
void GoalGoto_SetState(GOALGOTO *, int);
void func_0017D8A8(GOALGOTO *);
void func_002562A8(GOALTARGET *);
struct LO;
s128 PosLoWorld(LO *plo);
QW func_001C1EC0(void *, QW);
void FindClosestPointOnSegment(QW, QW, QW, VECTOR *, float *, float *);
int FFindPathzoneCrv(PATHZONE *, QW, QW, CRV *);
void MeasureCrv(CRV *);
}
/* whether the guard is next to the segment: beside its inside, near it in the plane and not far above or below */
static inline int FNearSegment(QW posGuard, const VECTOR &posClosest, float u)
{
    return u > 0.0f && u < 1.0f && LaneX(SqrtX(SquaredLengthXy(VectorSub(*(QW *)&posClosest, posGuard)))) < 50.0f
        && __builtin_fabsf(posClosest.z - LaneZInGeneralRegister(posGuard)) < 300.0f;
}

extern "C" void GoalGoto_Replan(GOALGOTO *goal)
{
    if (goal->state == GOALGOTOSTATE_None)
        return;
    if (!(GOAL_GUARD(goal)->grf & 2))
        return;
    if (func_001EF0A8(goal))
        return;
    GoalGoto_SetState(goal, GOALGOTOSTATE_Idle);
    func_0017D8A8(goal);
    GOALTARGET target;
    func_002562A8(&target);
    int state;
    if (goal->cpzlink == 0) {
        target = goal->targetResolved;
        state = GOALGOTOSTATE_FollowPath;
    } else {
        PZLINK *link = goal->apzlink[0];
        target = *(GOALTARGET *)&link->atarget[0];
        state = GOALGOTOSTATE_FollowToLink;
        if (link->field_0x120 == 0) {
            QW posGuard = PosLoWorld(goal->pstep);
            QW posStart = func_001C1EC0(&link->atarget[0], posGuard);
            QW posEnd = func_001C1EC0(&link->atarget[1], posGuard);
            VECTOR posClosest;
            float u;
            FindClosestPointOnSegment(posGuard, posStart, posEnd, &posClosest, &u, 0);
            if (FNearSegment(posGuard, posClosest, u))
                state = GOALGOTOSTATE_FollowRoute;
        }
    }
    if (state > GOALGOTOSTATE_Idle) {
        if (state < GOALGOTOSTATE_FollowRoute) {
            CRV *curve = (CRV *)GOAL_GUARD(goal)->pcrv;
            QW posGuard = PosLoWorld(goal->pstep);
            QW posTarget = func_001C1EC0(&target, posGuard);
            if (goal->fStraight) {
                curve->ccv = 2;
                curve->apos[0] = posGuard;
                curve->apos[1] = posTarget;
                MeasureCrv(curve);
            } else {
                PHYS *phys = goal->pstep->pphys;
                LINK *region = phys ? phys->plink : 0;
                PATHZONE *zone = region ? region->zone : 0;
                if (!FFindPathzoneCrv(zone, posGuard, posTarget, curve)) {
                    state = GOALGOTOSTATE_Snap;
                    goal->targetSnap = target;
                }
            }
        }
    }
    GoalGoto_SetState(goal, state);
    goal->tReplan = g_2dded0.t;
    goal->stampPzgraph = B_003DD490.ppzgraph->stamp;
}
