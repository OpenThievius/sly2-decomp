// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "stgswitch.h"
#include "pmfarg.h"
extern const PMFCONSTANT RO_002A7630;
extern char g_sw[];
extern "C" void QueueSwCallbackOnce(void *, void *, PMFARG, int);

void SetStgSwitchHitter(STGSWITCH *pstgswitch, LO *plo, int kind)
{
    pstgswitch->kind = kind;
    pstgswitch->ploHit = plo;
    QueueSwCallbackOnce(g_sw, pstgswitch, PMF_ARG(RO_002A7630, RO_002A7630.value), 0);
}
