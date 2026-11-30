// SPDX-License-Identifier: GPL-3.0-or-later
#include "goal.h"
#include "stepguard.h"
#include "vu0inline.h"
#include "ps2inline.h"

extern "C" {
QW PosLoWorld(void *plo);
QW func_00172760(GOAL *pgoal);
}

static inline float DistanceXy(QW from, QW to)
{
    return LaneX(SqrtX(SquaredLengthXy(VectorSub(from, to))));
}

extern "C" int func_00172658(GOAL *pgoal)
{
    if ((((STEPGUARD *)pgoal->pstep)->grf & 2) == 0 || ((STEPGUARD *)pgoal->pstep)->field_0xE78 == 2)
        return 1;
    void *ptarget = ((STEPGUARD *)pgoal->pstep)->field_0xE74;
    if (ptarget == 0)
        return 0;
    QW posTarget = PosLoWorld(ptarget);
    float distTarget = DistanceXy(posTarget, PosLoWorld(pgoal->pstep));
    QW posGoal = func_00172760(pgoal);
    float distGoal = DistanceXy(posGoal, PosLoWorld(pgoal->pstep));
    if (distGoal < distTarget + 50.0f)
        return 1;
    return 0;
}
