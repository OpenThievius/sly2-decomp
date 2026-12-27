// SPDX-License-Identifier: GPL-3.0-or-later
#include "amb.h"

extern "C" void SetAmbGrf(AMB *, s32, s32);

extern "C" void ContinueAmb(AMB *pamb)
{
    pamb->cPause--;
    if (pamb->cPause == 0)
        SetAmbGrf(pamb, AMB_GRF_PAUSE | AMB_GRF_CONTINUE, AMB_GRF_CONTINUE);
}
