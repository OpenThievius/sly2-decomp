// SPDX-License-Identifier: GPL-3.0-or-later
#include "emitter.h"
extern "C" {
EMITRIP *PemitripEnsureEmitter(EMITTER *, int);
void SetEmitterRipt(void *pemitter, int ript);
extern s32 B_002DE750;

s32 *PvEmitripEnsureEmitterRipt3(EMITTER *emitter, s32 ensk) {
    EMITPARAMS *params;
    s32 *result;

    if (ensk == 1) {
        SetEmitterRipt(emitter, 3);
        params = &emitter->pemitb->params;
    } else {
        params = (EMITPARAMS *)PemitripEnsureEmitter(emitter, ensk); /* the rip block and params share their words */
    }
    if (params->kind == 3) {
        result = &params->payload;
    } else {
        result = &B_002DE750;
    }
    return result;
}
}
