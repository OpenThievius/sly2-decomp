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
extern SW g_sw;
s32 Goal_FHasActiveLinked(GOAL *goal);
void GoalGoto_SetState(GOALGOTO *, int);
void GoalGoto_FindPath(GOALGOTO *);
void ClearGoalTarget(GOALTARGET *);
struct LO;
s128 PosLoWorld(LO *plo);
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
    if (Goal_FHasActiveLinked(goal))
        return;
    GoalGoto_SetState(goal, GOALGOTOSTATE_Idle);
    GoalGoto_FindPath(goal);
    GOALTARGET target;
    ClearGoalTarget(&target);
    int state;
    if (goal->cpzlink == 0) {
        target = goal->targetResolved;
        state = GOALGOTOSTATE_FollowPath;
    } else {
        PZLINK *link = goal->apzlink[0];
        target = link->atarget[0];
        state = GOALGOTOSTATE_FollowToLink;
        if (link->field_0x120 == 0) {
            QW posGuard = PosLoWorld(goal->pstep);
            QW posStart = PosGoalTarget(&link->atarget[0], posGuard);
            QW posEnd = PosGoalTarget(&link->atarget[1], posGuard);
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
            QW posTarget = PosGoalTarget(&target, posGuard);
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
    goal->stampPzgraph = g_sw.ppzgraph->stamp;
}
