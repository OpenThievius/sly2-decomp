// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "so.h"
#include "oxa.h"
extern SW g_sw;

extern "C" void RemoveDlEntry(DL *pdl, void *pv);
extern "C" {

void UnqueueSoOxaRecalc(SO *pso) {
    OXA *poxa = pso->poxa;
    if (poxa == 0)
        return;
    u64 grf = poxa->grf;
    if ((grf & OXA_GRF_RECALC) == 0)
        return;
    poxa->grf = grf & ~(u64)OXA_GRF_RECALC;
    RemoveDlEntry(&g_sw.dlOxaRecalc, pso->poxa);
}
}
