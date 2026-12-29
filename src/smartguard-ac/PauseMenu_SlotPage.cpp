#include "pausemenu.h"
extern "C" PAUSEITEM D_002BFDA8[], D_002BFE08[], D_002BFE68[];
extern "C" int CGc_FFindScreen(void *);
/* The slot page the menu shows (SLOTPAGE_*), -1 for none. */
extern "C" int PauseMenu_SlotPage(PAUSEMENU *pmenu)
{
    if (CGc_FFindScreen(pmenu) == 0)
        return -1;
    int depth = pmenu->depth;
    if (depth <= 0)
        return -1;
    PAUSEITEM *aitem = pmenu->apage[depth - 1].aitem;
    if (aitem == D_002BFDA8)
        return SLOTPAGE_NewGame;
    if (aitem == D_002BFE08)
        return SLOTPAGE_Load;
    if (aitem == D_002BFE68)
        return SLOTPAGE_Save;
    return -1;
}
