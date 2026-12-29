// SPDX-License-Identifier: GPL-3.0-or-later
#include "sohit.h"
#include "xp.h"

extern "C" {
void SoHit_AdjustNewXp(SOHIT *, XP *, int);
extern SO *g_2dfb80; /* the mount (Mount_Init stores a MOUNT there) */

void Chaser_AdjustNewXp(SOHIT *chaser, XP *pxp, s32 iside) {
    SoHit_AdjustNewXp(chaser, pxp, iside);
    if (chaser->dhp != 0) {
        SO *other = pxp->axpd[1 - iside].psoRoot;
        if (other == g_2dfb80) {
            SoHit_QueueTouch(chaser, other);
        }
    }
}
}
