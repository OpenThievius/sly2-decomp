#include "types.h"
#include "clock.h"
#include "ps2inline.h"
#include "vu0inline.h"

#include "stepguard.h"
#include "goals.h"
#include "phys.h"
#include "pathzone.h"
#include "link.h"
#include "act.h"
#ifndef __mips__
#include "sw.h"
extern SW g_sw;
#endif

extern "C" {
s32 Goal_FHasActiveLinked(GOAL *goal);
int func_00209098(STEPGUARD *);
int GoalNotice_FGiveUp(GOALNOTICE *);
int FFindNoticeSense(struct GOALNOTICE *notice);
int FCanSpotTarget(GOALNOTICE *);
void GoalNotice_SetState(GOALNOTICE *, int);
struct LO;
s128 PosLoWorld(LO *plo);
PATHZONE *PpathzoneFindPos(QW, int);
void ClearGoalTarget(GOALTARGET *);
void SetGoalTarget(GOALGOTO *pgoal, GOALTARGET *ptarget);
s32 FGoalReactDone(struct GOALREACT *goal);
s32 FGoalAnimDone(struct GOALANIM *goal);
s32 FGoalStandDone(struct GOALSTAND *pgoal);
struct LO;
void func_0020B140(STEPGUARD *guard, LO *target);
}
extern float D_FLT_002BE614;
#ifdef __mips__
extern float B_FLT_003E1BE8;
#else
#define B_FLT_003E1BE8 (*(float *)&g_sw.tNoticeNext)
#endif

static inline PATHZONE *ZoneOf(STEPGUARD *pguard)
{
    PHYS *pphys = pguard->pphys;
    LINK *plink = 0;
    if (pphys)
        plink = pphys->plink;
    PATHZONE *pzone = 0;
    if (plink)
        pzone = plink->zone;
    return pzone;
}

static inline int FMoved(QW current, QW last)
{
    return D_FLT_002BE614 < LaneX(SqrtX(SquaredLength(VectorSub(current, last))));
}

extern "C" void GoalNotice_Update(GOALNOTICE *pgoal)
{
    GOALTARGET target;
    Goal_Update(pgoal);
    int state;
    do {
        state = pgoal->state;
        switch (state) {
        case 0:
        case 3:
            if (!Goal_FHasActiveLinked(pgoal)) {
                if (func_00209098((STEPGUARD *)pgoal->pstep)) {
                    GoalNotice_SetState(pgoal, 5);
                } else if (GoalNotice_FGiveUp(pgoal)) {
                    GoalNotice_SetState(pgoal, 4);
                } else if (FFindNoticeSense(pgoal)) {
                    GoalNotice_SetState(pgoal, 1);
                } else if (FCanSpotTarget(pgoal)) {
                    GoalNotice_SetState(pgoal, 2);
                } else {
                    QW pos = PosLoWorld(pgoal->ptarget);
                    QW posStep = PosLoWorld(pgoal->pstep);
                    float distance = LaneX(SqrtX(SquaredLengthXy(VectorSub(pos, posStep))));
                    if (((STEPGUARD *)pgoal->pstep)->mode == 8 || ((STEPGUARD *)pgoal->pstep)->mode == 13) {
                        if (((STEPGUARD *)pgoal->pstep)->field_0xFC4 != 0)
                            /* the act's value is used here as a scale on the distance */
                            distance /= ((VECTOR *)&((ACT1 *)((STEPGUARD *)pgoal->pstep)->field_0xFC4)->posTarget)->x;
                    }
                    PATHZONE *pzone = PpathzoneFindPos(pos, 1);
                    if (pgoal->state != 0) {
                        if (pgoal->state == 3) {
                            STEPGUARD *pguardFar = (STEPGUARD *)pgoal->pstep;
                            if (distance < pguardFar->gNear && pzone == ZoneOf(pguardFar)) {
                                GoalNotice_SetState(pgoal, 0);
                            } else if (pgoal->pzone != pzone || FMoved(pos, pgoal->posLast)) {
                                pgoal->pzone = pzone;
                                pgoal->posLast = pos;
                                ClearGoalTarget(&target);
                                target.pos = pos;
                                SetGoalTarget((GOALGOTO *)pgoal->pgoalChild, &target);
                            }
                        }
                    } else {
                        STEPGUARD *pguardNear = (STEPGUARD *)pgoal->pstep;
                        if (pguardNear->gFar < distance || pzone != ZoneOf(pguardNear))
                            GoalNotice_SetState(pgoal, 3);
                    }
                }
            }
            break;
        case 1:
            if (func_00209098((STEPGUARD *)pgoal->pstep)) {
                GoalNotice_SetState(pgoal, 5);
            } else if (!Goal_FHasActiveLinked(pgoal)) {
                if (FGoalReactDone((GOALREACT *)pgoal->pgoalChild))
                    GoalNotice_SetState(pgoal, 0);
            }
            break;
        case 2:
            if (func_00209098((STEPGUARD *)pgoal->pstep)) {
                GoalNotice_SetState(pgoal, 5);
            } else if (!Goal_FHasActiveLinked(pgoal)) {
                if (FGoalStandDone((GOALSTAND *)pgoal->pgoalChild))
                    GoalNotice_SetState(pgoal, 0);
            }
            break;
        case 4:
            if (Goal_FHasActiveLinked(pgoal) == 0 && FGoalAnimDone((GOALANIM *)pgoal->pgoalChild) != 0)
                GoalNotice_SetState(pgoal, -1);
            break;
        case 5:
            if (Goal_FHasActiveLinked(pgoal) == 0 && func_00209098((STEPGUARD *)pgoal->pstep) == 0)
                GoalNotice_SetState(pgoal, 3);
            break;
        }
    } while (state != pgoal->state);
    STEPGUARD *pguard = (STEPGUARD *)pgoal->pstep;
    if (pguard->fActive != 0 && state < 4 && state >= 0 && g_2dded0.t >= pguard->tMin && g_2dded0.t >= B_FLT_003E1BE8)
        func_0020B140(pguard, pgoal->ptarget);
}
