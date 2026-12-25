/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "rip.h"

/* 1 for an owner whose effects do not collide (kind 1 does: BounceRipgRips) */
s32 func_001CE6C0(struct RIPG *owner) {
    return owner->kind != 1;
}
