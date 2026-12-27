// SPDX-License-Identifier: GPL-3.0-or-later
#include "jtzap.h"

extern "C" int FAsegaGone(void *);
extern "C" void ZapContinue(JTZAP *);

/* runs the continuation once the animation is gone, and again for as long as that changes the state */
extern "C" void UpdateZap(JTZAP *zap)
{
    int statePrev;
    do {
        statePrev = zap->state;
        if (FAsegaGone(zap->pjt->field_0x1030))
            ZapContinue(zap);
    } while (zap->state != -1 && zap->state != statePrev);
}
