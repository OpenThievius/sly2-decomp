// SPDX-License-Identifier: GPL-3.0-or-later
#include "fbsprite.h"
extern "C" void ClearMovieSlot(SLOT *);
extern "C" void RemoveMovieCharacter(MOVIECHAR *, SLOT *);
extern "C" void ClearSpriteInstance(SPRITE *psprite, int iinst)
{
    SPRITEINST *pinst = (SPRITEINST *)(iinst * 0x18 + (sptr)psprite->insts);
    int count = pinst->cslot;
    SLOT *aslot = pinst->aslot;
    for (int i = 0; i < count; i++) {
        SLOT *pslot = &aslot[i];
        if (pslot->pchar)
            RemoveMovieCharacter(pslot->pchar, pslot);
        else
            ClearMovieSlot(pslot);
    }
}
