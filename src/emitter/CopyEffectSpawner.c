/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "emitter.h"

void CloneXfm();

/* A copy of an emitter shares its spawn record. */
void CopyEffectSpawner(struct EMITTER *emitter) {
    struct EMITB *record;

    CloneXfm();
    record = emitter->pemitb;
    record->cref += 1;
}
