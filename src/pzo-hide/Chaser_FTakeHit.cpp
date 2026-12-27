// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "pzo_hide.h"
extern "C" {
void Chaser_SetState(CHASER *, int);
void bevy_camera_follow_activity(void *mgr, int event, void *arg);
int func_0017F1D0(CHASER *, int *);
extern char B_002DEB30;

int Chaser_FTakeHit(CHASER *pchaser, int *pmsg) {
    if (pchaser->state == 4) {
        return 0;
    }
    if (func_0017F1D0(pchaser, pmsg) == 0) {
        return 0;
    }
    int health = pchaser->hp;
    if (health >= 0) {
        if (health <= 0) {
            bevy_camera_follow_activity(&B_002DEB30, 0x18, pchaser);
        }
        Chaser_SetState(pchaser, 4);
    }
    return 1;
}
}
