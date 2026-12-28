// SPDX-License-Identifier: GPL-3.0-or-later
#include "emitter.h"
extern "C" {
EMITPARAMS *PemitblipEnsureSuv(EMITTER *, s32);
void SetSuvBlipmk(EMITTER *, s32);
extern s32 B_002DE750;

s32 *PvEmitblipEnsureSuvBlipmk2(EMITTER *emitter, s32 ensk) {
    EMITPARAMS *params;
    s32 *result;

    if (ensk == 1) {
        SetSuvBlipmk(emitter, 2);
        params = &emitter->pemitb->params;
    } else {
        params = PemitblipEnsureSuv(emitter, ensk);
    }
    if (params->kind == 2) {
        result = &params->payload;
    } else {
        result = &B_002DE750;
    }
    return result;
}
}
