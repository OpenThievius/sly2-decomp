#include "pausemenu.h"

extern "C" {
void func_001AF390(PAUSEMENU *pmenu, s32 citem, PAUSEITEM *aitem);
extern PAUSEMENU g_pausemenu;

/* an item's pfnActivate: opens a sub-page from the item's citemSub and aitemSub */
void func_001B06D8(PAUSEITEM *pitem) {
    func_001AF390(&g_pausemenu, pitem->citemSub, pitem->aitemSub);
    if (pitem != 0) {
        pitem->grf |= PAUSEITEMF_KeepOpen;
    }
}
}
