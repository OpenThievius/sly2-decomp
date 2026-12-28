/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pathzone.h"
#include "types.h"

struct CG;
struct LSG;
int ClsgClipEdgeToCg(struct CG *pcg, QW pos0, QW pos1, int clsgMax, struct LSG *alsg, int grf);

s32 ClsgClipEdgeToPathzone(struct PATHZONE *pzone, QW posStart, QW posEnd, s32 mode, void *plsg, s32 clsgMax) {
    return ClsgClipEdgeToCg(&pzone->cg, posStart, posEnd, mode, plsg, clsgMax);
}
