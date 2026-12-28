// SPDX-License-Identifier: GPL-3.0-or-later
#include "goals.h"
#include "ps2inline.h"
#include "vu0inline.h"

struct LO;
extern "C" s128 PosLoWorld(LO *plo);

extern "C" s32 GoalFollowCrv_FAtEnd(GOALFOLLOWCRV *pgoal)
{
    if (pgoal->open == 0)
        return 0;
    QW positionWorld = PosLoWorld((LO *)pgoal->pstep);
    QW offsetToEnd = VectorSub(positionWorld, pgoal->posEnd);
    float distanceToEnd = LaneX(SqrtX(SquaredLengthXy(offsetToEnd)));
    return distanceToEnd <= pgoal->field_0x64;
}
