// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "so.h"
#include "oxa.h"
extern SW B_003DD490;

extern "C" {
void RemoveDlEntry(DL *pdl, void *pv);
void func_001F4BA8(SO *pso);

void func_001F4D50(SO *pso) {
    func_001F4BA8(pso);
    OXA *poxa = pso->poxa;
    if (poxa != 0) {
        u64 grf = poxa->grf;
        if (grf & OXA_GRF_DIRTY) {
            poxa->grf = grf & ~(u64)OXA_GRF_DIRTY;
            RemoveDlEntry(&B_003DD490.dlOxaDirty, pso->poxa);
        }
    }
}
}
