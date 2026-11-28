/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "blot.h"
#include "fbsprite.h"
/* Retail loads slot->iinst (lw 0x58($s0)) in the delay slot of the isprite test, before either branch,
 * so the source reads it into a local after the pchar checks; the else branch indexes the child sprite's
 * INST array with it and passes cslot/aslot straight from ainst[iinst]. The add/mul colours are literal
 * stores that loop.c hoists and reload spills to 0x24/0x28, as in PlayRootSpriteLabelIndex.
 * StopSpriteInstance takes (SPRITE *, int iinst) as its matched source does: retail passes iinst in $a1. */
extern "C" {
void StopSpriteInstance(SPRITE *, int);

void ClearSle(void *);
int IinstFindFreeSprite(SPRITE *);
void StartSpriteInstance(float, SPRITE *, int, int, void *, unsigned *, unsigned *);
int FStartSpriteDepthInstance(BLOT *pblot, int isprite, int ilabel, int idDepth, int cslot, SLOT *aslot)
{
    if (aslot == 0) {
        SPRITEINST *root = ((SPRITE *)pblot->asprite)[0].insts;
        cslot = root->cslot;
        aslot = root->aslot;
    }
    for (int islot = 0; islot < cslot; islot++) {
        SLOT *slot = &aslot[islot];
        MOVIECHAR *pchar = slot->pchar;
        if (pchar == 0 || pchar->type != 4)
            continue;
        int iinst = slot->iinst;
        if (pchar->id == isprite) {
            if (idDepth == slot->idDepth) {
                StopSpriteInstance(&((SPRITE *)pblot->asprite)[isprite], iinst);
                ClearSle(&slot->pslNext);
                slot->iinst = IinstFindFreeSprite(&((SPRITE *)pblot->asprite)[isprite]);
                unsigned argbaAdd[4];
                unsigned argbaMul[4];
                argbaAdd[0] = 0x7F7F7F7F;
                argbaMul[0] = 0xFFFFFFFF;
                StartSpriteInstance(0.0f, &((SPRITE *)pblot->asprite)[isprite], ilabel, slot->iinst, &slot->xf, argbaAdd, argbaMul);
                return 1;
            }
        } else {
            SPRITEINST *ainst = ((SPRITE *)pblot->asprite)[pchar->id].insts;
            if (FStartSpriteDepthInstance(pblot, isprite, ilabel, idDepth, ainst[iinst].cslot, ainst[iinst].aslot))
                return 1;
        }
    }
    return 0;
}
}
