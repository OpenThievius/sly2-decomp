// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "asegmsg.h"
#include "goal.h"
#include "stepguard.h"
#include "goals.h"
extern "C" ASEGA *PasegaFromAnimref(ANIMREF *pref);
extern "C" s32 Goal_FHandleMessage(void *pgoal, int msgid, void *pv);
extern "C" int GoalStand_FHandleMessage(GOALSTAND *pgoal, int message, ASEGMSG *pmsg)
{
    if (message == 9 && pgoal->state == 0 && ((GOALANIM *)pgoal->pgoalChild)->panimref != 0 &&
        PasegaFromAnimref(((GOALANIM *)pgoal->pgoalChild)->panimref) == pmsg->pasega) {
        switch (pmsg->event) {
        case 0x31:
            ((STEPGUARD *)pgoal->pstep)->field_0xF60 = 1;
            return 1;
        case 0x32:
            ((STEPGUARD *)pgoal->pstep)->field_0xF60 = 0;
            return 1;
        }
    }
    return Goal_FHandleMessage(pgoal, message, pmsg);
}
