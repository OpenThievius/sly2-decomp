// SPDX-License-Identifier: GPL-3.0-or-later
#include "amb.h"

struct LM;
extern LM g_2bbb60;
extern "C" float GLimitLm__FP2LMf(LM *, float);
extern "C" void SetAmbGrf(AMB *, int, int);

extern "C" void SetAmbVolume(AMB *pamb, float volume)
{
    volume = GLimitLm__FP2LMf(&g_2bbb60, volume);
    if ((int)(volume * AMB_VOLUME_STEPS) != (int)(pamb->volume * AMB_VOLUME_STEPS)) {
        pamb->volume = volume;
        SetAmbGrf(pamb, AMB_GRF_VOLUME, AMB_GRF_VOLUME);
    }
}
