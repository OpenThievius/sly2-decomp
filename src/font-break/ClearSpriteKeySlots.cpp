#include "sly2.h"
#include "fbsprite.h"
extern "C" {
void RemoveMovieCharacter(MOVIECHAR *, SLOT *);
void ClearMovieSlot(SLOT *);
void ClearSpriteKeySlots(SPRITELABEL *plabel, int ikey, int iinst)
{
    SPRITEKEY *pkey = &plabel->akey[ikey];
    SLOT *aslot = plabel->psprite->insts[iinst].aslot;
    for (int iclear = 0; iclear < pkey->cclear; iclear++) {
        SLOT *pslot = &aslot[pkey->aclear[iclear]];
        if (pslot->pchar != 0)
            RemoveMovieCharacter(pslot->pchar, pslot);
        else
            ClearMovieSlot(pslot);
    }
}
}
