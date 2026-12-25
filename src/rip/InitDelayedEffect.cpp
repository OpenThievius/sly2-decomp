// SPDX-License-Identifier: GPL-3.0-or-later
#include "rip.h"
extern "C" {
extern QW D_002BBB50; /* (1, 0, 0, 0): opaque for its whole life */

/* Starts a delayed effect (MATCH): its size runs from `scale` to 1 over its life. */
void InitDelayedEffect(RIP *effect, QW pos, float scale, SO *target) {
    InitEffect(effect, pos, scale, target);
    effect->field_0x30 = D_002BBB50;
    effect->radius.c2 = 0.0f;
    effect->radius.c0 = scale;
    effect->radius.c1 = 1.0f - scale;
}

}
