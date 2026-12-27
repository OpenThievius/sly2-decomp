// SPDX-License-Identifier: GPL-3.0-or-later
#include "cg.h"

extern "C" {
/* PcgtPointInCgSafe also takes a grf (CG_ALL_LEAVES), which this call does not pass */
void *PcgtPointInCgSafe(CG *pcg, CGE *pcgeFirst, QW point);
QW PosClosestOnCgt(void *pcgt, QW point);

int FFindClosestPointInCg(CG *pcg, QW point, QW *ppos) {
    void *pcgt = PcgtPointInCgSafe(pcg, pcg->acge, point);
    if (pcgt == 0) {
        return 0;
    }
    *ppos = PosClosestOnCgt(pcgt, point);
    return 1;
}
}
