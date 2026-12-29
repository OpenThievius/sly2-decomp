// SPDX-License-Identifier: GPL-3.0-or-later
#include "mount.h"
#include "wkr.h"
#include "jobmgr.h"
extern "C" s32 FSwHandsOff(SW *psw);
extern "C" void Mount_SetState(MOUNT *, int);
extern "C" void Mount_UpdateHealthBlot(MOUNT *);
extern "C" void bevy_camera_follow_activity(JOBMGR *mgr, int event, void *arg);
struct SOHIT;
extern "C" int SoHit_FTakeHit(SOHIT *psohit, WKR *pwkr);
extern "C" JOBMGR g_jobmgr;
extern "C" SW g_sw;
extern "C" int g_2e1e00;
extern "C" int Mount_FTakeHit(MOUNT *pmount, WKR *pwkr)
{
    int state = pmount->state;
    if (state < 5) {
        if (state >= 2)
            return 0;
    }
    if (FSwHandsOff(&g_sw) != 0)
        return 0;
    if ((g_2e1e00 & 1) != 0)
        return 0;
    if (SoHit_FTakeHit(pmount, pwkr) == 0)
        return 0;
    Mount_UpdateHealthBlot(pmount);
    if (pmount->hp > 0) {
        bevy_camera_follow_activity(&g_jobmgr, 0xF, pwkr->psoSource);
        Mount_SetState(pmount, 2);
    } else {
        Mount_SetState(pmount, 4);
    }
    return 1;
}
