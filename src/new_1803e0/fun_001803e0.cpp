// SPDX-License-Identifier: GPL-3.0-or-later
#include "sohitturner.h"
#include "xp.h"

#define CID_SOHIT 0x47

extern "C" {
s32 FIsBasicDerivedFrom(SO *, s32);
void func_0017F1A0(SOHITTURNER *, XP *, s32);
void func_0017F5B0(SOHIT *, void *);
}

/* A new contact: queues a touch on the other side's object; with fBounce set only a SOHIT is touched, and the contact bounces fully. */
extern "C" void func_001803E0(SOHITTURNER *psohit, XP *pxp, int iside)
{
    func_0017F1A0(psohit, pxp, iside);
    SO *pso = pxp->axpd[1 - iside].pso;
    if (FIsBasicDerivedFrom(pso, CID_SOHIT) != 0 || psohit->fBounce == 0)
        func_0017F5B0(psohit, pso);
    if (psohit->fBounce != 0)
        pxp->bounce = 1.0f;
}
