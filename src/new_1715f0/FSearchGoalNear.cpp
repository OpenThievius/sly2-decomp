// SPDX-License-Identifier: GPL-3.0-or-later
#include "goal.h"
#include "stepguard.h"
#include "vu0inline.h"
#include "ps2inline.h"

extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
QW PosSearchGoal(GOAL *pgoal);
}

static inline float DistanceXy(QW from, QW to)
{
    return LaneX(SqrtX(SquaredLengthXy(VectorSub(from, to))));
}

extern "C" int FSearchGoalNear(GOAL *pgoal)
{
    if ((((STEPGUARD *)pgoal->pstep)->grf & 2) == 0 || ((STEPGUARD *)pgoal->pstep)->field_0xE78 == 2)
        return 1;
    LO *ptarget = ((STEPGUARD *)pgoal->pstep)->field_0xE74;
    if (!ptarget)
        return 0;
    QW posTarget = PosLoWorld(ptarget);
    float distTarget = DistanceXy(posTarget, PosLoWorld(pgoal->pstep));
    QW posGoal = PosSearchGoal(pgoal);
    float distGoal = DistanceXy(posGoal, PosLoWorld(pgoal->pstep));
    if (distGoal < distTarget + 50.0f)
        return 1;
    return 0;
}
