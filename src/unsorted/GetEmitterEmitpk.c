/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "emitter.h"

s32 GetEmitterEmitpk(struct EMITTER *emitter) {
    return emitter->pemitb->emitpk;
}
