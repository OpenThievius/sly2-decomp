// SPDX-License-Identifier: GPL-3.0-or-later
#include "amb.h"
#include "basicvptr.h"
extern "C" {
void SetAmbGrf(AMB *, s32, s32);
extern u8 D_002D9C70[]; /* the vtable of the emitter class InitAmb builds (overrides InitAmbBase's) */

AMB *InitAmb(AMB *pamb, s32 sfxid)
{
    InitAmbBase(pamb);
    pamb->sfxid = sfxid;
    ((BASICVPTR *)pamb)->vtable = D_002D9C70;
    SetAmbGrf(pamb, AMB_GRF_START, AMB_GRF_START);
    return pamb;
}
}
