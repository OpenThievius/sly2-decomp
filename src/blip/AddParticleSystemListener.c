/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "blipview.h"

struct BASIC;
int FIsBasicDerivedFrom(struct BASIC *pbasic, int cidBase);
void SubscribeLoObject(struct BASIC *plo, struct BASIC *ploTarget);

#define CLASS_ID_EMITTER 0x1D

/* Has an object told when the particle system ends; an emitter also becomes its source and lends it its radius. */
void AddParticleSystemListener(struct BLIPGVIEW *blipg, struct LOVIEW *listener) {
    SubscribeLoObject((struct BASIC *)blipg, (struct BASIC *)listener);
    if (FIsBasicDerivedFrom((struct BASIC *)listener, CLASS_ID_EMITTER) != 0) {
        blipg->ploSource = listener;
        blipg->radius = listener->radius;
    }
}
