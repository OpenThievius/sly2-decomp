/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "ripkinds.h"

struct LO;
s128 PosLoWorld(struct LO *object);

/* Moves the effect to where its host object is. */
void MoveFacingEffect(struct GLINT *effect) {
    effect->rip.posPrev = effect->rip.pos;
    effect->rip.pos = PosLoWorld(effect->host);
}
