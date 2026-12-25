/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "rip.h"

/* Hands an effect owner the spawn record's float at 0xD4 (Sly 1: the margin added to its bounds). */
void SetRipgEmitb__FP4RIPGP5EMITB(struct RIPG *owner, struct EMITB *record) {
    owner->field_0x158 = record->params.field_0x14;
}
