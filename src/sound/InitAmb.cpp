// SPDX-License-Identifier: GPL-3.0-or-later
#include "amb.h"
#include "basicvptr.h"
extern "C" {
void SetAmbGrf(AMB *, s32, s32);
extern u8 g_vtableAmb[]; /* the vtable of the emitter class InitAmb builds (overrides InitAmbBase's) */

AMB *InitAmb(AMB *pamb, s32 sfxid)
{
    InitAmbBase(pamb);
    pamb->sfxid = sfxid;
    ((BASICVPTR *)pamb)->vtable = g_vtableAmb;
    SetAmbGrf(pamb, AMB_GRF_START, AMB_GRF_START);
    return pamb;
}
}
