// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "clock.h"
#include "guard.h"
extern float g_dtJumperRest;
extern "C" {
void SetJumperState(JUMPER *, int);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
struct FALLCHECK;
struct ASEGA;
s32 FAsegaGone(ASEGA *asega);
void UpdateJumper(JUMPER *pjumper)
{
    int state;
    do {
        state = pjumper->state;
        switch (state) {
        case 1:
            if (pjumper->pso->psoSurface != 0 && pjumper->tState + 0.15f < g_2dded0.t)
                SetJumperState(pjumper, 3);
            else if (pjumper->tLandStart <= g_2dded0.t)
                SetJumperState(pjumper, 2);
            break;
        case 2:
            if (pjumper->pso->psoSurface != 0 || g_dtJumperRest < g_2dded0.t - pjumper->tLand)
                SetJumperState(pjumper, 3);
            else if (pjumper->tLand <= g_2dded0.t) {
                if (pjumper->fTrackTarget != 0)
                    SetJumperState(pjumper, 3);
                else if (FIsBasicDerivedFrom(pjumper->pso, CID_STEPGUARD))
                    EnableFallCheck(((STEPGUARD *)pjumper->pso)->pfallcheck);
            }
            break;
        case 3:
            if (FAsegaGone(pjumper->pasega))
                SetJumperState(pjumper, 4);
            break;
        }
    } while (state != pjumper->state);
}
}
