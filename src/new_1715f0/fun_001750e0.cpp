// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goal.h"
#include "goals.h"
extern "C" int GoalAnim_FHandleMessage(GOALANIM *, int, int *);
extern "C" void SetXfKind(STEPGUARD *, XF *, int);
extern "C" int func_00209518(void *);
int func_001750E0(GOALANIM *pgoal, int nMsg, int *pmsg)
{
    if (nMsg == 9 && pgoal->panimref != 0 && func_00209518(pgoal->panimref) == pmsg[0]) {
        switch (pmsg[2]) {
        case 0x29:
            ((STEPGUARD *)pgoal->pstep)->fLock = 1;
            SetXfKind(((STEPGUARD *)pgoal->pstep), ((STEPGUARD *)pgoal->pstep)->pxfAngular, 2);
            return 1;
        case 0x2a:
            ((STEPGUARD *)pgoal->pstep)->fLock = 0;
            if (pgoal->ptarget == 0)
                SetXfKind(((STEPGUARD *)pgoal->pstep), ((STEPGUARD *)pgoal->pstep)->pxfAngular, 1);
            return 1;
        }
    }
    return GoalAnim_FHandleMessage(pgoal, nMsg, pmsg);
}
