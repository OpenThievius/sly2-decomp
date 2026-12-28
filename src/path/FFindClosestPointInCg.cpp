// SPDX-License-Identifier: GPL-3.0-or-later
#include "cg.h"

extern "C" {
void *PcgtPointInCgSafe(CG *pcg, CGE *pcgeFirst, QW point, int grf);
QW PosClosestOnCgt(void *pcgt, QW point);

int FFindClosestPointInCg(CG *pcg, QW point, QW *ppos, int grf) {
    void *pcgt = PcgtPointInCgSafe(pcg, pcg->acge, point, grf);
    if (pcgt == 0) {
        return 0;
    }
    *ppos = PosClosestOnCgt(pcgt, point);
    return 1;
}
}
