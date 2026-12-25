/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "rip.h"

extern QW D_002C1F90; /* the opacity over its life: (0, 4, -4) */
extern QW D_002C1FA0; /* the size over its life: (0.25, 3, -3) */

/* the RIP's size curve, RIP::radius in C++, as the quadword copied here */
struct RIPSIZECURVE {
    u8 unknown_0x0[0x20];
    QW sizeCurve;
};

/* Starts an effect that faces the camera (GLINT): half a second of life with its own opacity and size curves. */
void InitGlint__FP5GLINTP6VECTORfP2SO(struct RIP *effect, QW pos, float scale, struct SO *target) {
    InitRip__FP3RIPP6VECTORfP2SO(effect, pos, scale, target);
    effect->dtLifetime = 0.5f;
    effect->field_0x30 = D_002C1F90;
    ((struct RIPSIZECURVE *)effect)->sizeCurve = D_002C1FA0;
}
