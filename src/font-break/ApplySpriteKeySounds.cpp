// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "fbsprite.h"
#include "amb.h"
#include "sndsystem.h"

extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" {
AMB *NewEmitter(int);
struct LO;
void *StartStream(SNDSYSTEM *, int, int);
void StopStream(SNDSYSTEM *);
extern SNDSYSTEM g_sndsystem;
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
            StartStream(&g_sndsystem, pkey->aactionRec[iaction].arg, 0);
            break;
        case 3:
            StopStream(&g_sndsystem);
            break;
        }
    }
}
