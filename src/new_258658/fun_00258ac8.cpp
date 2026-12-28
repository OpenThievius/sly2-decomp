// SPDX-License-Identifier: GPL-3.0-or-later
#include "emitter.h"
extern "C" void SetEmitterEmitok(EMITTER *, int);
extern "C" int *func_00258AC8(EMITTER *emitter, int ensk)
{
    if (ensk == 1)
        SetEmitterEmitok(emitter, EMITOK_POINT);
    return &emitter->pemitb->emitok;
}
