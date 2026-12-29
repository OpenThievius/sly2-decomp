// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "stepguard.h"
#include "goals.h"
#include "asegmsg.h"
struct ANIMEVENTMSG;
extern "C" int GoalAnim_FHandleMessage(GOALANIM *goal, int message, ANIMEVENTMSG *data);
struct ASEGA;
struct ANIMREF;
extern "C" ASEGA *PasegaFromAnimref(ANIMREF *pref);
extern "C" void EndJumperFlight(JUMPER *pjumper);
extern "C" int GoalTrack_FHandleMessage(GOALTRACK *pgoal, int nMsg, ANIMEVENTMSG *pmsg)
{
    if (nMsg == 9 && pgoal->panimref != 0 && PasegaFromAnimref(pgoal->panimref) == ((ASEGMSG *)pmsg)->pasega) {
        switch (((ASEGMSG *)pmsg)->event) {
        case 0x2D:
            ((STEPGUARD *)pgoal->pstep)->fFlag = 1;
            return 1;
        case 0x2E:
            ((STEPGUARD *)pgoal->pstep)->fFlag = 0;
            return 1;
        case 0x30:
            pgoal->fTrackTarget = 0;
            EndJumperFlight((JUMPER *)pgoal->panimref->pinst);
            return 1;
        }
    }
    return GoalAnim_FHandleMessage(pgoal, nMsg, pmsg);
}
