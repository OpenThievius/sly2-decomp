// SPDX-License-Identifier: GPL-3.0-or-later
#include "goals.h"
#include "step.h"
#include "sly2.h"
#include "stepguard.h"
#include "hitfx.h"
#include "clock.h"
#include "so_api.h"
struct CMOBJ;
extern CMOBJ B_002DDF40;
extern "C" void GoalAnim_Update(GOAL *);
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" void JoltCm(CMOBJ *, int);
extern "C" void GoalHit_Update(GOALHIT *pgoal)
{
    GoalAnim_Update(pgoal);
    STEPGUARD *pguard = (STEPGUARD *)pgoal->pstep;
    HITFX *phitfx = pguard->phitfx;
    phitfx->pos = PosLoWorld(pguard);
    float tDue = g_2dded0.t + 0.0001f;
    if (pgoal->tJolt < tDue) {
        pgoal->tJolt = 3.4028235e38f;
        JoltCm(&B_002DDF40, 0);
    }
    if (pgoal->tLimit < tDue) {
        pgoal->tLimit = 3.4028235e38f;
        func_001F7A68((STEPGUARD *)pgoal->pstep, 2);
    }
}
