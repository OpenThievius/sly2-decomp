// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "fbsprite.h"
#include "amb.h"
#include "sndsystem.h"

extern "C" {
AMB *NewEmitter(int);
void SetEmitterUnpositioned(AMB *, int);
void *StartStream(SNDSYSTEM *, int, int);
void StopStream(SNDSYSTEM *);
void StopAmb(AMB *, float);
extern SNDSYSTEM B_003DD040;
}

static inline void StopAmbRef(AMB **ppamb)
{
    if (ppamb != 0 && *ppamb != 0) {
        StopAmb(*ppamb, 0.0f);
        VirtualRefPtr_Assign(ppamb, 0);
    }
}

/* applies the sound actions of one key of a label: start or stop the instance's ambient, start or stop the stream */
extern "C" void ApplySpriteKeySounds(SPRITELABEL *plabel, int ikey, int iinst)
{
    SPRITEKEY *pkey = &plabel->akey[ikey];
    for (int iaction = 0; iaction < pkey->cactionRec; iaction++) {
        switch (pkey->aactionRec[iaction].kind) {
        case 0: {
            AMB *pamb = NewEmitter(pkey->aactionRec[iaction].arg);
            SetEmitterUnpositioned(pamb, 0);
            if (pamb->Slot8() == 2)
                plabel->psprite->insts[iinst].ramb = pamb;
            break;
        }
        case 1:
            if (plabel->psprite->insts[iinst].ramb)
                StopAmbRef(&plabel->psprite->insts[iinst].ramb.pamb);
            break;
        case 2:
            StartStream(&B_003DD040, pkey->aactionRec[iaction].arg, 0);
            break;
        case 3:
            StopStream(&B_003DD040);
            break;
        }
    }
}
