/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "emitter.h"

struct XFM;

struct XFM;
void CloneXfm(struct XFM *pxfmNew, struct XFM *pxfmSrc);

/* A copy of an emitter shares its spawn record. */
void CopyEffectSpawner(struct EMITTER *emitter, struct EMITTER *emitterSrc) {
    struct EMITB *record;

    CloneXfm((struct XFM *)emitter, (struct XFM *)emitterSrc);
    record = emitter->pemitb;
    record->cref += 1;
}
