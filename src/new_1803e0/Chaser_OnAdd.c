/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"

struct CHASER;

void Chaser_SetState(struct CHASER *pchaser, s32 state);              /* extern */
void SoHit_OnAdd(struct CHASER *pchaser, void *pool);                /* extern */

void Chaser_OnAdd(struct CHASER *pchaser, void *pool) {
    SoHit_OnAdd(pchaser, pool);
    Chaser_SetState(pchaser, 0);
}
