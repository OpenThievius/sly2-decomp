// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "pmfarg.h"
#include "jt.h"
#include "loot.h"
#include "sw.h"
#include "xp.h"
extern "C" SW g_sw;
extern "C" const PMFCONSTANT g_pmfReturnLootToGuard;
extern "C" void AdjustSoNewXp(struct SO *pso, struct XP *pxp, int ixpd);
extern "C" int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
extern "C" void QueueSwCallbackOnce(void *, SO *, PMFARG, int);
extern "C" void AdjustLootNewXp(LOOT *ploot, XP *pxp, int iside)
{
    AdjustSoNewXp(ploot, pxp, iside);
    if (ploot->state == LOOTS_DROPPED) {
        if (!FIsBasicDerivedFrom(pxp->axpd[1 - iside].psoRoot, CID_JT))
            QueueSwCallbackOnce(&g_sw, ploot, PMF_ARG(g_pmfReturnLootToGuard, g_pmfReturnLootToGuard.value), 0);
    }
}
