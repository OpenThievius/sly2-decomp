// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "clock.h"
#include "stepguard.h"
#include "goals.h"
#include "asega.h"

/* the saved animation progress and the time it was saved */
static inline f32 *SavedProgress(STEPGUARD *pguard)
{
    return pguard->animSaved;
}

extern "C" {
s32 FIsGuardInSgs(struct STEPGUARD *pguard, s32 sgs);
void StartAnimref(float gStart, ANIMREF *ref, STEPGUARD *owner, int grf);
void StopAnimref(ANIMREF *);
void Goal_MarkInactive(GOAL *goal);
void SetGuardHeadingGoal(void *, GOALANIM *);
struct GUARDHEADING;
void ResetGuardHeading(GUARDHEADING *pheading, struct GOALANIM *pgoal);
}

extern "C" void GoalAnim_SetState(GOALANIM *goal, s32 state)
{
    if (goal->state != state) {
        goal->state = state;
        goal->tState = g_2dded0.t;
        switch (state) {
        case 0: {
            SetGuardHeadingGoal(&((STEPGUARD *)goal->pstep)->heading, goal);
            ANIMREF *animref = goal->panimref;
            f32 tStart;
            if (animref->kind == 0 && FIsGuardInSgs(((STEPGUARD *)goal->pstep), 9) != 0 && g_2dded0.t == SavedProgress(((STEPGUARD *)goal->pstep))[1]) {
                tStart = ((ASEG *)goal->panimref->pdata)->tLength * SavedProgress(((STEPGUARD *)goal->pstep))[0];
            } else {
                tStart = 0.0f;
            }
            StartAnimref(tStart, goal->panimref, ((STEPGUARD *)goal->pstep), goal->panimref->grf | 1);
            return;
        }
        case 1:
            Goal_MarkInactive(goal);
            if (goal->panimref != 0) {
                if (goal->panimref->kind == 0 && FIsGuardInSgs(((STEPGUARD *)goal->pstep), 9) != 0) {
                    ANIMREF *animref = goal->panimref;
                    SavedProgress(((STEPGUARD *)goal->pstep))[0] = ((ASEGA *)animref->pinst)->tLocal / ((ASEG *)animref->pdata)->tLength;
                    SavedProgress(((STEPGUARD *)goal->pstep))[1] = g_2dded0.t;
                }
                StopAnimref(goal->panimref);
                goal->panimref = 0;
                ResetGuardHeading(&((STEPGUARD *)goal->pstep)->heading, goal);
            }
            ((STEPGUARD *)goal->pstep)->fLock = 0;
            break;
        }
    }
}
