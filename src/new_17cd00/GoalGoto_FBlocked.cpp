// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
extern "C" s32 GoalFollowCrv_FBlocked(GOAL *pgoalFollow);
extern "C" s32 GoalGoto_FBlocked(GOALGOTO *pgoal)
{
    switch (pgoal->state) {
    case GOALGOTOSTATE_FollowPath:
    case GOALGOTOSTATE_FollowToLink:
        return GoalFollowCrv_FBlocked(pgoal->pgoalChild);
    }
    return 0;
}
