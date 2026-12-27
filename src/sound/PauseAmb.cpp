// SPDX-License-Identifier: GPL-3.0-or-later
#include "amb.h"
extern "C" void SetAmbGrf(AMB *, s32, s32);

extern "C" void PauseAmb(AMB *pamb)
{
    pamb->cPause++;
    if (pamb->cPause == 1)
        SetAmbGrf(pamb, AMB_GRF_PAUSE | AMB_GRF_CONTINUE, AMB_GRF_PAUSE);
}
