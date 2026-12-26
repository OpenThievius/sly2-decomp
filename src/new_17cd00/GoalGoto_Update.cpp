// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
#include "goal.h"
#include "pathzone.h"
#include "sw.h"
#include "goals.h"
extern "C" SW B_003DD490;
extern "C" float g_2dded0;
extern "C" float D_FLT_002BE75C;
extern "C" float D_FLT_002BE758;
extern "C" void func_001EEF98(GOALGOTO *);
extern "C" int func_001EF0A8(GOALGOTO *);
extern "C" int GoalFollowCrv_FAtEnd(GOALFOLLOWCRV *);
extern "C" void GoalGoto_SetState(GOALGOTO *, int);
extern "C" int func_001792E8(GOALFOLLOWCRVANIM *);
extern "C" float SMaxCrv(void *);
extern "C" void GetPathPosFromS(void *, float, void *, void *);
extern "C" int func_0017E570(GOAL *);
extern "C" int func_0017EAE8(GOAL *);
extern "C" void GoalGoto_Replan(GOALGOTO *);
extern "C" void GoalGoto_Update(GOALGOTO *goal)
{
    int previous;
    func_001EEF98(goal);
    if ((((STEPGUARD *)goal->pstep)->grf & 2) == 0)
        return;
    while (!func_001EF0A8(goal)) {
        previous = goal->state;
        switch (previous) {
        case 1:
        case 2: {
            GOALFOLLOWCRVANIM *follow = (GOALFOLLOWCRVANIM *)goal->pgoalChild;
            if (previous == 2 && GoalFollowCrv_FAtEnd(follow)) {
                GoalGoto_SetState(goal, 3);
            } else if (g_2dded0 - goal->field_0xA0 > D_FLT_002BE758 || goal->field_0xA4 != B_003DD490.ppzgraph->stamp) {
                GoalGoto_Replan(goal);
            } else if (func_001792E8(follow)) {
                float ahead = follow->s + D_FLT_002BE75C;
                float max = SMaxCrv(follow->pcrv);
                goal->targetSnap.pcrv = 0;
                goal->targetSnap.plo = 0;
                GetPathPosFromS(follow->pcrv, ahead < max ? ahead : max, &goal->targetSnap.pos, 0);
                ((VECTOR *)&goal->targetSnap.pos)->z = ((VECTOR *)goal->pstep->ppos)->z;
                GoalGoto_SetState(goal, 5);
            }
            break;
        }
        case 3:
            if (func_0017E570(goal->pgoalChild))
                GoalGoto_Replan(goal);
            break;
        case 5:
            if (func_0017EAE8(goal->pgoalChild))
                GoalGoto_Replan(goal);
            break;
        }
        if (previous == goal->state)
            break;
    }
}
