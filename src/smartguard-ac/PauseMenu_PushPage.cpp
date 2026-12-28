// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "pausemenu.h"
extern "C" void PauseMenu_SetState(PAUSEMENU *pmenu, unsigned state);
/* Opens a sub-page over the top page, on the same blot and with the same labels. */
extern "C" void PauseMenu_PushPage(PAUSEMENU *pmenu, int citem, PAUSEITEM *aitem)
{
    PauseMenu_SetState(pmenu, PAUSESTATE_SwitchOut);
    PAUSELABELS *plabels;
    BLOT *pblot;
    PAUSEPAGE *ppageNew;
    int depth = pmenu->depth;
    if (depth > 0) {
        ppageNew = &pmenu->apage[depth - 1];
        pblot = ppageNew->pblot;
        plabels = ppageNew->plabels;
    }
    pmenu->depthNext = depth + 1;
    ppageNew = &pmenu->apage[depth];
    memset(ppageNew, 0, sizeof(PAUSEPAGE));
    ppageNew->aitem = aitem;
    ppageNew->pblot = pblot;
    ppageNew->fSub = 1;
    ppageNew->plabels = plabels;
    ppageNew->citem = citem;
    for (int iitem = 0; iitem < ppageNew->citem; iitem++) {
        PAUSEITEM *pitem = &ppageNew->aitem[iitem];
        if (pitem->pfnEnter)
            pitem->pfnEnter(pitem);
    }
}
