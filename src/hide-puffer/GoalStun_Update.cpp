// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "goal.h"
#include "step.h"
#include "sw.h"
#include "goals.h"
#include "clock.h"
#include "hitfx.h"
extern "C" void GoalStun_SetState(GOALB0 *, int);
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" HITFX *PhitfxSpawn(HITFXDEF *pdef, QW pos, LO *ploTarget);
extern "C" SW g_sw;
extern "C" float D_FLT_002BE6C0;
extern "C" void GoalStun_Update(GOALB0 *pgoal)
{
    Goal_Update(pgoal);
    int state;
    do {
        state = pgoal->state;
        if (state < 4) {
            if (state >= 2) {
                if (pgoal->pstep->psoSurface != 0)
                    GoalStun_SetState(pgoal, -1);
            }
        }
    } while (state != pgoal->state);
    if (state == 1 || state == 4) {
        if (D_FLT_002BE6C0 < g_2dded0.t - pgoal->tEffect) {
            pgoal->tEffect = g_2dded0.t;
            HITFX *phitfx = PhitfxSpawn((HITFXDEF *)g_sw.phitfxdef, PosLoWorld(pgoal->pstep), pgoal->pstep);
            phitfx->level = 3;
        }
    }
}
