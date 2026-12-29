// SPDX-License-Identifier: GPL-3.0-or-later
#include "amb.h"
#include "sly2.h"

extern "C" void SetAmbGrf(AMB *, int, int);

extern "C" void StopAmb(AMB *pamb, float fadeSeconds)
{
    pamb->fadeSeconds = fadeSeconds;
    SetAmbGrf(pamb, AMB_GRF_ALL, AMB_GRF_STOP);
}
