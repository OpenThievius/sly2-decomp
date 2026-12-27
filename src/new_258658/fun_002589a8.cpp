// SPDX-License-Identifier: GPL-3.0-or-later
#include "emitter.h"
extern "C" {

EMITPARAMS *PemitblipEnsureEmitter(EMITTER *, s32);
EMITPARAMS *PemitripEnsureEmitter(EMITTER *, s32);

void func_002589A8(EMITTER *emitter, s32 emitpk) {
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
