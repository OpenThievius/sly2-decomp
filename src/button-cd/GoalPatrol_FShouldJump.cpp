// SPDX-License-Identifier: GPL-3.0-or-later
#include "goalpatrol.h"
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" int FFindSurfaceAlongUp(float sStart, float sEnd, QW *ppos, s64 fSteepOk, void *pfnFilter);
extern "C" int GoalPatrol_FShouldJump(GOALPATROL *pgoal) {
    STEPGUARD *pguard = GOAL_GUARD(pgoal);
    if (pguard->psoSurface != 0) {
        return 0;
    }
    QW pos = PosLoWorld(pguard);
    return FFindSurfaceAlongUp(100.0f, -250.0f, &pos, 1, 0) == 0;
}
