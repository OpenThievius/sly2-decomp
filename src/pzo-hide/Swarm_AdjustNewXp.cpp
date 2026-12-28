// SPDX-License-Identifier: GPL-3.0-or-later
#include "pzo_hide.h"
#include "xp.h"

extern "C" {
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
void func_0017F1A0(SOHIT *psohit, XP *pxp, int iside);
struct SOHIT;
void func_0017F5B0(SOHIT *pso, void *pother);

void Swarm_AdjustNewXp(SWARM *swarm, XP *pxp, s32 iside)
{
    void *plo;

    func_0017F1A0(swarm, pxp, iside);
    if (swarm->dhp != 0) {
        plo = pxp->axpd[1 - iside].pso;
        if (FIsBasicDerivedFrom((BASIC *)plo, 0x47) != 0) {
            func_0017F5B0(swarm, plo);
        }
    }
}
}
