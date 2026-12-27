#include "pausemenu.h"
extern "C" void PauseMenu_Push(PAUSEMENU *, int, PAUSEITEM *, BLOT *, PAUSELABELS *);
extern PAUSEMENU B_003D9ED0;

/* an item's pfnActivate: pushes the page of the item's sub-items */
void func_001B0688(PAUSEITEM *pitem) {
    PauseMenu_Push(&B_003D9ED0, pitem->citemSub, pitem->aitemSub, 0, pitem->plabelsSub);
    if (pitem != 0) {
        pitem->grf |= PAUSEITEMF_KeepOpen;
    }
}
