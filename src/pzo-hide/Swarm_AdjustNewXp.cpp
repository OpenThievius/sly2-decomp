// SPDX-License-Identifier: GPL-3.0-or-later
#include "pzo_hide.h"
#include "xp.h"

extern "C" {
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
void SoHit_AdjustNewXp(SOHIT *psohit, XP *pxp, int iside);
struct SOHIT;
void SoHit_QueueTouch(SOHIT *pso, void *pother);

void Swarm_AdjustNewXp(SWARM *swarm, XP *pxp, s32 iside)
{
    void *plo;

    SoHit_AdjustNewXp(swarm, pxp, iside);
    if (swarm->dhp != 0) {
        plo = pxp->axpd[1 - iside].pso;
        if (FIsBasicDerivedFrom((BASIC *)plo, 0x47) != 0) {
            SoHit_QueueTouch(swarm, plo);
        }
    }
}
}
