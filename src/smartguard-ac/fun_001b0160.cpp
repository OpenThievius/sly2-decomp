// SPDX-License-Identifier: GPL-3.0-or-later
#include "pausemenu.h"
extern PAUSEITEM D_002BFDA8[];
extern "C" int CGc_FFindScreen(void *);
/* Whether the new game slot page is showing, or is the one about to appear. */
extern "C" int func_001B0160(PAUSEMENU *pmenu)
{
    if (!CGc_FFindScreen(pmenu)) return 0;
    int depth = pmenu->depth;
    if (depth <= 0) return 0;
    PAUSEPAGE *ppage = &pmenu->apage[depth - 1];
    if (pmenu->state == PAUSESTATE_Enter) {
        int depthNext = pmenu->depthNext;
        if (depth < depthNext) ppage = &pmenu->apage[depthNext - 1];
    }
    return ppage->aitem == D_002BFDA8;
}
