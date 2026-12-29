// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "stepguard.h"
#include "goals.h"
extern "C" {
void Goal_Pop(GOAL **);
struct LO;
s128 PosLoWorld(LO *plo);
int FFindSurfaceAlongUp(float sStart, float sEnd, QW *ppos, s64 fSteepOk, void *pfnFilter);
int func_0017D608(QW *);
struct GOAL *PushStepGoal(struct STEP *pstep, s32 type);
void ClearGuardPathMode(STEPGUARD *);
extern QW g_2a2dd0;
}
extern "C" void GoalSnapToPoint_Snap(GOALSNAPTOPOINT *pgoal)
{
    Goal_Pop(&pgoal->pgoalChild);
    QW pos = PosGoalTarget(&pgoal->target, PosLoWorld(pgoal->pstep));
    if (!FFindSurfaceAlongUp(150.0f, -250.0f, &pos, 1, 0))
        func_0017D608(&pos);
    if (((STEPGUARD *)pgoal->pstep)->grf & 1) {
        GOALJUMP *pjump = (GOALJUMP *)PushStepGoal(pgoal->pstep, GOALCID_Jump);
        pjump->posTarget = pos;
        pjump->fTrackTarget = 1;
        pjump->Activate();
    } else {
        ClearGuardPathMode((STEPGUARD *)pgoal->pstep);
        pos = VectorSub(pos, pgoal->pstep->posLocal);
        pgoal->pstep->TranslateToPos(pos);
        pgoal->pstep->Slot35(g_2a2dd0);
        pgoal->pstep->Slot36(g_2a2dd0);
    }
}
