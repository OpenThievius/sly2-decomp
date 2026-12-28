#include "pausemenu.h"
extern PAUSEMENU g_pausemenu;

/* an item's pfnActivate: pushes the page of the item's sub-items */
void func_001B0688(PAUSEITEM *pitem) {
    PauseMenu_Push(&g_pausemenu, pitem->citemSub, pitem->aitemSub, 0, pitem->plabelsSub);
    if (pitem != 0) {
        pitem->grf |= PAUSEITEMF_KeepOpen;
    }
}
