// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "pmfarg.h"
#include "jt.h"
#include "loot.h"
#include "sw.h"
#include "xp.h"
extern "C" SW B_003DD490;
extern "C" const PMFCONSTANT D_002A4B58;
extern "C" void func_001F4FB0(SO *, XP *, int);
extern "C" int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
extern "C" void QueueSwCallbackOnce(void *, SO *, PMFARG, int);
extern "C" void AdjustLootNewXp(LOOT *ploot, XP *pxp, int iside)
{
    func_001F4FB0(ploot, pxp, iside);
    if (ploot->state == LOOTS_DROPPED) {
        if (!FIsBasicDerivedFrom(pxp->axpd[1 - iside].psoRoot, CID_JT))
            QueueSwCallbackOnce(&B_003DD490, ploot, PMF_ARG(D_002A4B58, D_002A4B58.value), 0);
    }
}
