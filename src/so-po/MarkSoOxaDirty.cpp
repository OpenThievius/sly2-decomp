// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "so.h"
#include "oxa.h"
extern SW g_sw;

extern "C" void AppendDlEntry(DL *pdl, void *pv);
extern "C" {

void MarkSoOxaDirty(SO *pso) {
    QueueSoOxaRecalc(pso);
    OXA *poxa = pso->poxa;
    if (poxa != 0) {
        u64 grf = poxa->grf;
        if (!(grf & OXA_GRF_DIRTY)) {
            poxa->grf = grf | OXA_GRF_DIRTY;
            AppendDlEntry(&g_sw.dlOxaDirty, pso->poxa);
        }
    }
}
}
