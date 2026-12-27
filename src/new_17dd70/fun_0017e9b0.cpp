// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "stepguard.h"
#include "goals.h"
extern "C" {
void Goal_Pop(GOAL **);
struct LO;
s128 PosLoWorld(LO *plo);
QW func_001C1EC0(GOALTARGET *, QW);
int FFindSurfaceAlongUp(float sStart, float sEnd, QW *ppos, s64 fSteepOk, void *pfnFilter);
int func_0017D608(QW *);
GOAL *func_00205438(STEP *, int);
void ClearGuardPathMode(STEPGUARD *);
extern QW g_2a2dd0;
}
extern "C" void func_0017E9B0(GOALSNAPTOPOINT *pgoal)
{
    Goal_Pop(&pgoal->pgoalChild);
    QW pos = func_001C1EC0(&pgoal->target, PosLoWorld(pgoal->pstep));
    if (!FFindSurfaceAlongUp(150.0f, -250.0f, &pos, 1, 0))
        func_0017D608(&pos);
    if (((STEPGUARD *)pgoal->pstep)->grf & 1) {
        GOALJUMP *pjump = (GOALJUMP *)func_00205438(pgoal->pstep, GOALCID_Jump);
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
