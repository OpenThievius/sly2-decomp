// SPDX-License-Identifier: GPL-3.0-or-later
#include "cg.h"

extern "C" {
CGF *PcgtPointInCgSafe(CG *pcg, CGE *pcge, QW pos, int grf);
QW PosClosestOnCgt(CGF *pcgf, QW pos);

int FFindClosestPointInCg(CG *pcg, QW point, QW *ppos, int grf) {
    CGF *pcgt = PcgtPointInCgSafe(pcg, pcg->acge, point, grf);
    if (pcgt == 0) {
        return 0;
    }
    *ppos = PosClosestOnCgt(pcgt, point);
    return 1;
}
}
