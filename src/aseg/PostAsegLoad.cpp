// SPDX-License-Identifier: GPL-3.0-or-later
#include "asega.h"
#include "pmfarg.h"
#include "sw.h"

extern "C" void PostLoLoad(LO *plo);
extern "C" {
void QueueSwCallback(SW *, ASEG *, PMFARG, void *);
extern SW B_003DD490;
extern const PMFCONSTANT D_002A46C8;
void PostAsegLoad(ASEG *paseg)
{
    PostLoLoad(paseg);
    ASEGDEFAULT *pdefault = paseg->pdefault;
    if (pdefault != 0) {
        QueueSwCallback(&B_003DD490, paseg, PMF_ARG(D_002A46C8, D_002A46C8.value), pdefault);
    }
}
}
