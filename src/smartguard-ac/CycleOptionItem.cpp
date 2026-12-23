// SPDX-License-Identifier: GPL-3.0-or-later
#include "pausemenu.h"

extern PAUSEMENU B_003D9ED0;
extern "C" void PauseMenu_ApplyOption(PAUSEMENU *, PAUSEITEM *);

/* An item that cycles through a list of kinds: takes the kind after its own (citemSub counts the list, which such an item keeps in the
   aitemSub slot), then applies it */
extern "C" void CycleOptionItem(PAUSEITEM *pitem)
{
    s32 *akind = (s32 *)pitem->aitemSub;
    for (int i = 0; i < pitem->citemSub; i++) {
        if (pitem->kind == akind[i]) {
            i++;
            pitem->kind = akind[i % pitem->citemSub];
            break;
        }
    }
    PauseMenu_ApplyOption(&B_003D9ED0, pitem);
    pitem->grf |= 2;
}
