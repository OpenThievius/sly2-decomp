// SPDX-License-Identifier: GPL-3.0-or-later
#include "pausemenu.h"

extern PAUSEMENU g_pausemenu;

/* For an item that cycles through a list of kinds (kept in aitemSub, citemSub long): takes the kind after its own, then applies it. */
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
    PauseMenu_ApplyOption(&g_pausemenu, pitem);
    pitem->grf |= PAUSEITEMF_KeepOpen;
}
