// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "so.h"
#include "oxa.h"
extern SW B_003DD490;

extern "C" void AppendDlEntry(DL *pdl, void *pv);
extern "C" {

void func_001F4B58(SO *pso) {
    OXA *poxa = pso->poxa;
    if (poxa != 0) {
        u64 grf = poxa->grf;
        if ((grf & OXA_GRF_RECALC) == 0) {
            poxa->grf = grf | OXA_GRF_RECALC;
            AppendDlEntry(&B_003DD490.dlOxaRecalc, pso->poxa);
        }
    }
}
}
