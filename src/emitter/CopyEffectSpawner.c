/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "emitter.h"

void CloneXfm(struct EMITTER *, struct EMITTER *);

/* A copy of an emitter shares its spawn record. */
void CopyEffectSpawner(struct EMITTER *emitter, struct EMITTER *emitterSrc) {
    struct EMITB *record;

    CloneXfm(emitter, emitterSrc);
    record = emitter->pemitb;
    record->cref += 1;
}
