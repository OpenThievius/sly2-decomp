// SPDX-License-Identifier: GPL-3.0-or-later
#include "emitter.h"
extern "C" {

EMITRIP *PemitblipEnsureEmitter(EMITTER *pemitter, int ensk);
EMITRIP *PemitripEnsureEmitter(EMITTER *pemitter, int ensk);

void SetEmitterEmitpk(EMITTER *emitter, s32 emitpk) {
    switch (emitpk) {
    case EMITPK_BLIP:
        PemitblipEnsureEmitter(emitter, 1);
        return;
    case EMITPK_RIP:
        PemitripEnsureEmitter(emitter, 1);
        break;
    }
}
}
