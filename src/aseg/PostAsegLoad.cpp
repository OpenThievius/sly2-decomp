// SPDX-License-Identifier: GPL-3.0-or-later
#include "asega.h"
#include "pmfarg.h"
#include "sw.h"

extern "C" void PostLoLoad(LO *plo);
extern "C" {
void QueueSwCallback(SW *, ASEG *, PMFARG, void *);
extern SW g_sw;
extern const PMFCONSTANT g_pmfPostAsegLoadCallback;
void PostAsegLoad(ASEG *paseg)
{
    PostLoLoad(paseg);
    ASEGDEFAULT *pdefault = paseg->pdefault;
    if (pdefault != 0) {
        QueueSwCallback(&g_sw, paseg, PMF_ARG(g_pmfPostAsegLoadCallback, g_pmfPostAsegLoadCallback.value), pdefault);
    }
}
}
