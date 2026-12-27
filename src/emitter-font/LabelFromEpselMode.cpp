// SPDX-License-Identifier: GPL-3.0-or-later
#include "epsel.h"
extern "C" {
extern int *D_002BE080[];
extern int *D_002BE1B8[];
s32 LabelFromEpselMode(EPSEL *pepsel) {
    s32 mode = pepsel->mode;
    if (mode == -1) return -1;
    if (mode == 8) {
        s32 sub = pepsel->sub;
        if (sub != -1)
            return D_002BE1B8[pepsel->irowReplay][sub];
    }
    return D_002BE080[pepsel->episode][pepsel->mode];
}
}
