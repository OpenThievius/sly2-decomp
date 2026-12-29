// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goal.h"
#include "goals.h"
#include "asegmsg.h"
struct ANIMEVENTMSG;
extern "C" int GoalAnim_FHandleMessage(GOALANIM *goal, int message, ANIMEVENTMSG *data);
extern "C" void SetXfKind(SO *pso, XF *pxf, int kind);
struct ASEGA;
struct ANIMREF;
extern "C" ASEGA *PasegaFromAnimref(ANIMREF *pref);
extern "C" int GoalAnim9E_FHandleMessage(GOALANIM *pgoal, int nMsg, ANIMEVENTMSG *pmsg)
{
    if (nMsg == 9 && pgoal->panimref != 0 && PasegaFromAnimref(pgoal->panimref) == ((ASEGMSG *)pmsg)->pasega) {
        switch (((ASEGMSG *)pmsg)->event) {
        case 0x29:
            ((STEPGUARD *)pgoal->pstep)->fLock = 1;
            SetXfKind(((STEPGUARD *)pgoal->pstep), ((STEPGUARD *)pgoal->pstep)->pxfAngular, 2);
            return 1;
        case 0x2A:
            ((STEPGUARD *)pgoal->pstep)->fLock = 0;
            if (pgoal->ptarget == 0)
                SetXfKind(((STEPGUARD *)pgoal->pstep), ((STEPGUARD *)pgoal->pstep)->pxfAngular, 1);
            return 1;
        }
    }
    return GoalAnim_FHandleMessage(pgoal, nMsg, pmsg);
}
