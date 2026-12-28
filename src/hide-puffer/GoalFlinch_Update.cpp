// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "stepguard.h"
#include "goals.h"
#include "hitfx.h"
extern "C" void GoalAnim_Update(GOALANIM *goal);
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" void GoalFlinch_SetState(GOALFLINCH*, int);
extern "C" void GoalFlinch_Update(GOALFLINCH *pgoal)
{
    GoalAnim_Update(pgoal);
    int state;
    do {
        state = pgoal->stateFlinch;
        if (state == 0 && g_2dded0.t > pgoal->tNext) {
            GoalFlinch_SetState(pgoal, 1);
        }
    } while (pgoal->stateFlinch != state);
    STEPGUARD *pguard = (STEPGUARD *)pgoal->pstep;
    HITFX *phitfx = pguard->phitfx;
    phitfx->pos = PosLoWorld(pguard);
}
