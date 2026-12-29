#include "pausemenu.h"

extern "C" {
void PauseMenu_PushPage(PAUSEMENU *pmenu, s32 citem, PAUSEITEM *aitem);
extern PAUSEMENU g_pausemenu;

/* an item's pfnActivate: opens a sub-page from the item's citemSub and aitemSub */
void OpenSubPage(PAUSEITEM *pitem) {
    PauseMenu_PushPage(&g_pausemenu, pitem->citemSub, pitem->aitemSub);
    if (pitem != 0) {
        pitem->grf |= PAUSEITEMF_KeepOpen;
    }
}
}
