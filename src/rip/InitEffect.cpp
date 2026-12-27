// SPDX-License-Identifier: GPL-3.0-or-later
#include "rip.h"
#include "clock.h"
extern "C" {
extern QW D_002C1F50;        /* the default opacity curve */
extern QW RO_002A2D00[3];    /* the identity rotation */

/* The start every kind of effect shares: born now, one second of life, a constant size, unturned at `pos`. */
void InitEffect(RIP *effect, QW pos, float scale, SO *target) {
    effect->tStart = g_2dded0.t;
    effect->dtLifetime = 1.0f;
    effect->psoTouch = target;
    effect->radius.c0 = scale;
    effect->field_0x30 = D_002C1F50;
    effect->posPrev = pos;
    effect->pos = pos;
    effect->rotation.row[0] = RO_002A2D00[0];
    effect->rotation.row[1] = RO_002A2D00[1];
    effect->rotation.row[2] = RO_002A2D00[2];
}

}
