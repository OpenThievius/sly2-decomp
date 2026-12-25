/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "blipview.h"

s32 FIsBasicDerivedFrom(void *object, s32 classId);
void SubscribeLoObject(void *object, void *listener);

#define CLASS_ID_EMITTER 0x1D

/* Has an object told when the particle system ends; an emitter also becomes its source and lends it its radius. */
void SubscribeBlipgObject__FP5BLIPGP2LO(struct BLIPGVIEW *blipg, struct LOVIEW *listener) {
    SubscribeLoObject(blipg, listener);
    if (FIsBasicDerivedFrom(listener, CLASS_ID_EMITTER) != 0) {
        blipg->ploSource = listener;
        blipg->radius = listener->radius;
    }
}
