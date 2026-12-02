// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "so.h"
#include "oxa.h"
extern SW B_003DD490;

extern "C" {
void AppendDlEntry(DL *pdl, void *pv);
void func_001F4B58(SO *pso);

void func_001F4BF8(SO *pso) {
    func_001F4B58(pso);
    OXA *poxa = pso->poxa;
    if (poxa != 0) {
        u64 grf = poxa->grf;
        if (!(grf & 2)) {
            poxa->grf = grf | 2;
            AppendDlEntry(&B_003DD490.dlOxaDirty, pso->poxa);
        }
    }
}
}
