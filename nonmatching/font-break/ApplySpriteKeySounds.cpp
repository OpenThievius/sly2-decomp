// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "fbsprite.h"
#include "amb.h"
extern "C" {
AMB *NewEmitter(int);
void SetEmitterUnpositioned(AMB *, LO *);
void StartStream(void *);
void StopStream(void *);
void StopAmb(AMB *, float);
void VirtualRefPtr_Assign(AMB **, AMB *);
extern char B_003DD040[];
}
struct SPRITEACTION { unsigned kind; int arg; };
static inline void StopAmbRef(AMB **ppamb)
{
    if (ppamb != 0) {
        if (*ppamb != 0) {
            StopAmb(*ppamb, 0.0f);
            VirtualRefPtr_Assign(ppamb, 0);
        }
    }
}
// applies the sound actions of one key of a label: start or stop the instance's ambient, start or stop the stream
extern "C" void ApplySpriteKeySounds(SPRITELABEL *plabel, int ikey, int iinst)
{
    SPRITEKEY *pkey = (SPRITEKEY *)((char *)plabel->akey + (ikey << 5));
    for (int iaction = 0; iaction < pkey->cactionRec; iaction++) {
        SPRITEACTION *paction = &pkey->aactionRec[iaction];
        switch (paction->kind) {
        case 0: {
            AMB *pamb = NewEmitter(paction->arg);
            SetEmitterUnpositioned(pamb, 0);
            if (pamb->Slot8() == 2)
                VirtualRefPtr_Assign(&plabel->psprite->insts[iinst].ramb.pamb, pamb);
            break;
        }
        case 1:
            StopAmbRef(&plabel->psprite->insts[iinst].ramb.pamb);
            break;
        case 2:
            StartStream(B_003DD040);
            break;
        case 3:
            StopStream(B_003DD040);
            break;
        }
    }
}
