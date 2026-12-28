/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pathzone.h"

int FFindClosestPointInCg(struct CG *pcg, QW point, QW *ppos, int grf);

s32 FFindPathzoneClosestPoint(struct PATHZONE *pzone, QW pos, QW *pposOut, s32 grf) {
    return FFindClosestPointInCg(&pzone->cg, pos, pposOut, grf);
}
