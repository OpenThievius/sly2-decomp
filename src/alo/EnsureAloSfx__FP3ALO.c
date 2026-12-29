/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "alo.h"


void Carry_UpdateReach(struct CARRYPART *pcarry);

void EnsureAloSfx__FP3ALO(struct ALO *palo) {
    if (palo->sfx.field_0x108 == 0) {
        Carry_UpdateReach(&palo->sfx);
    }
}
