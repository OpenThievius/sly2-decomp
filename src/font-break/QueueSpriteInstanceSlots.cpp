#include "sly2.h"
#include "fbsprite.h"
#include "blot.h"
extern "C" void QueueMovieCharacter(MOVIECHAR *, SLOT *, int);
struct SL;
extern "C" void PrependSlEntry(SL *psl, void *pv);

extern "C" void QueueSpriteInstanceSlots(SPRITELABEL *label, int iinst, int fFade)
{
    SPRITEINST *inst = (SPRITEINST *)(iinst * sizeof(SPRITEINST) + (uptr)label->psprite->insts);
    SLOT *aslot = inst->aslot;
    for (int islot = inst->cslot - 1; islot >= 0; islot--) {
        SLOT *pslot = &aslot[islot];
        if (pslot->pchar != 0) {
            QueueMovieCharacter(pslot->pchar, pslot, fFade);
        } else if (pslot->maskMode == 4) {
            PrependSlEntry(&label->pblot->sl, pslot);
        }
    }
}
