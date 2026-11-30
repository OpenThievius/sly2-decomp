// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "clock.h"
#include "stepguard.h"
#include "goals.h"

/* ANIMREF (guard.h) has no view of its source and times: the two words below are read only by this function */
struct AnimSource {
    u8 unknown_0x0[0x74];
    f32 length;
};

struct AnimTimes {
    u8 unknown_0x0[0x1C];
    f32 elapsed;
};

/* the pair the animation's progress is saved in when a goal stops: STEPGUARD's animSaved, read through one pointer
   (indexing the member directly at each use scores 10) */
static inline f32 *SavedRate(STEPGUARD *actor)
{
    return actor->animSaved;
}

extern "C" {
s32 FIsGuardInSgs(STEPGUARD *, s32);
void StartAnimref(ANIMREF *, STEPGUARD *, s32, f32);
void StopAnimref(ANIMREF *);
void func_001EF038(GOALANIM *);
void func_00209788(void *, GOALANIM *);
void func_00209790(void *, GOALANIM *);
}

extern "C" void GoalAnim_SetState(GOALANIM *goal, s32 state)
{
    if (goal->state != state) {
        goal->state = state;
        goal->tState = g_2dded0.t;
        switch (state) {
        case 0: {
            func_00209788(&((STEPGUARD *)goal->pstep)->heading, goal);
            ANIMREF *animref = goal->panimref;
            f32 rate;
            if (animref->kind == 0 && FIsGuardInSgs(((STEPGUARD *)goal->pstep), 9) != 0 && g_2dded0.t == SavedRate(((STEPGUARD *)goal->pstep))[1]) {
                rate = ((AnimSource *)goal->panimref->pdata)->length * SavedRate(((STEPGUARD *)goal->pstep))[0];
            } else {
                rate = 0.0f;
            }
            StartAnimref(goal->panimref, ((STEPGUARD *)goal->pstep), goal->panimref->grf | 1, rate);
            return;
        }
        case 1:
            func_001EF038(goal);
            if (goal->panimref != 0) {
                if (goal->panimref->kind == 0 && FIsGuardInSgs(((STEPGUARD *)goal->pstep), 9) != 0) {
                    ANIMREF *animref = goal->panimref;
                    SavedRate(((STEPGUARD *)goal->pstep))[0] = ((AnimTimes *)animref->pinst)->elapsed / ((AnimSource *)animref->pdata)->length;
                    SavedRate(((STEPGUARD *)goal->pstep))[1] = g_2dded0.t;
                }
                StopAnimref(goal->panimref);
                goal->panimref = 0;
                func_00209790(&((STEPGUARD *)goal->pstep)->heading, goal);
            }
            ((STEPGUARD *)goal->pstep)->fLock = 0;
            break;
        }
    }
}
