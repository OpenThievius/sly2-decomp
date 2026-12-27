// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "goal.h"
#include "step.h"
#include "sw.h"
#include "goals.h"
#include "clock.h"
#include "hitfx.h"
extern "C" void func_001EEF98(void);
extern "C" void func_0017A8C8(GOALB0 *, int);
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" HITFX *PhitfxSpawn(BASIC *, QW, STEP *);
extern "C" SW B_003DD490;
extern "C" float D_FLT_002BE6C0;
void func_0017A7F8(GOALB0 *pgoal)
{
    func_001EEF98();
    int state;
    do {
        state = pgoal->state;
        if (state < 4) {
            if (state >= 2) {
                if (pgoal->pstep->psoSurface != 0)
                    func_0017A8C8(pgoal, -1);
            }
        }
    } while (state != pgoal->state);
    if (state == 1 || state == 4) {
        if (D_FLT_002BE6C0 < g_2dded0.t - pgoal->tEffect) {
            pgoal->tEffect = g_2dded0.t;
            HITFX *phitfx = PhitfxSpawn(B_003DD490.phitfxdef, PosLoWorld(pgoal->pstep), pgoal->pstep);
            phitfx->level = 3;
        }
    }
}
