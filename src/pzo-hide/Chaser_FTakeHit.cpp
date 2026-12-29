// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "pzo_hide.h"
#include "jobmgr.h"
extern "C" {
void Chaser_SetState(CHASER *, int);
void bevy_camera_follow_activity(JOBMGR *mgr, int event, void *arg);
struct WKR;
int SoHit_FTakeHit(SOHIT *psohit, WKR *pwkr);
extern JOBMGR g_jobmgr;

int Chaser_FTakeHit(CHASER *pchaser, WKR *pmsg) {
    if (pchaser->state == 4) {
        return 0;
    }
    if (SoHit_FTakeHit(pchaser, pmsg) == 0) {
        return 0;
    }
    int health = pchaser->hp;
    if (health >= 0) {
        if (health <= 0) {
            bevy_camera_follow_activity(&g_jobmgr, 0x18, pchaser);
        }
        Chaser_SetState(pchaser, 4);
    }
    return 1;
}
}
