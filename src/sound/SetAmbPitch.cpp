// SPDX-License-Identifier: GPL-3.0-or-later
#include "amb.h"
extern "C" void SetAmbGrf(AMB *, s32, s32);
extern "C" void SetAmbPitch(AMB *pamb, float pitch)
{
    if (pitch != pamb->pitch) {
        pamb->pitch = pitch;
        SetAmbGrf(pamb, AMB_GRF_PITCH, AMB_GRF_PITCH);
    }
}
