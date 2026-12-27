// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "emitter.h"
extern "C" EMITRIP *PemitripEnsureEmitter(EMITTER *, int);
extern "C" int GetEmitterRipt(void *pemitter)
{
    return PemitripEnsureEmitter((EMITTER *)pemitter, 0)->ript;
}
