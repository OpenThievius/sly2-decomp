// SPDX-License-Identifier: GPL-3.0-or-later
#include "epsel.h"
extern "C" {
extern int *g_aalabelEpselMode[];
extern int *g_alabelEpselReplay[];
s32 LabelFromEpselMode(EPSEL *pepsel) {
    s32 mode = pepsel->mode;
    if (mode == -1) return -1;
    if (mode == 8) {
        s32 sub = pepsel->sub;
        if (sub != -1)
            return g_alabelEpselReplay[pepsel->irowReplay][sub];
    }
    return g_aalabelEpselMode[pepsel->episode][pepsel->mode];
}
}
