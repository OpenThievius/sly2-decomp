/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pzo_hide.h"

struct CHASER;
void SoHit_ResetState(struct SOHIT *pso);
void Chaser_SetState(struct CHASER *, s32);

void Chaser_Reset(struct CHASER *chaser) {
    SoHit_ResetState(chaser);
    Chaser_SetState(chaser, 0);
}
