/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "blipview.h"

struct LO;

struct LO;
void UpdateLo(struct LO *plo);

void UpdateParticleSystem(struct BLIPGVIEW *blipg) {
    UpdateLo((struct LO *)blipg);
}
