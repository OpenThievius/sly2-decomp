// SPDX-License-Identifier: GPL-3.0-or-later
#include "emitter.h"
extern "C" void SetEmitterEmitok(EMITTER *, int);
extern "C" sptr PemitboxEnsureEmitter(EMITTER *emitter, int ensk)
{
    if (ensk == 1)
        SetEmitterEmitok(emitter, EMITOK_BOX);
    return emitter->pemitb->field_0x30;
}
