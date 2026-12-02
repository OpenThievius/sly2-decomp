// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "so.h"
#include "oxa.h"
extern SW B_003DD490;

extern "C" {
void RemoveDlEntry(DL *pdl, void *pv);

void func_001F4BA8(SO *pso) {
    OXA *poxa = pso->poxa;
    if (poxa == 0)
        return;
    u64 grf = poxa->grf;
    if ((grf & 1) == 0)
        return;
    poxa->grf = grf & ~1UL;
    RemoveDlEntry(&B_003DD490.dlOxaRecalc, pso->poxa);
}
}
