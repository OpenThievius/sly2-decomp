// SPDX-License-Identifier: GPL-3.0-or-later
#include "jtzap.h"

extern "C" s32 FAsegaGone(ASEGA *asega);
extern "C" void ZapContinue(JTZAP *);

/* runs the continuation once the animation is gone, and again for as long as that changes the state */
extern "C" void UpdateZap(JTZAP *zap)
{
    int statePrev;
    do {
        statePrev = zap->state;
        if (FAsegaGone((ASEGA *)zap->pjt->field_0x1030))
            ZapContinue(zap);
    } while (zap->state != -1 && zap->state != statePrev);
}
