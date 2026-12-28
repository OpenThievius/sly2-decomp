/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "emitter.h"
s32 GetEmitterEmitok(struct EMITTER *emitter) {
    return emitter->pemitb->emitok;
}
