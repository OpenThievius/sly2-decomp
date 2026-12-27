// SPDX-License-Identifier: GPL-3.0-or-later
#include "amb.h"
#include "sly2.h"

void SetAmbGrf(AMB *, int, int);

void StopAmb(AMB *pamb, float fadeSeconds)
{
    pamb->fadeSeconds = fadeSeconds;
    SetAmbGrf(pamb, AMB_GRF_ALL, AMB_GRF_STOP);
}
