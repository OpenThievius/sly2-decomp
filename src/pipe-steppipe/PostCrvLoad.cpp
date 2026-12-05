// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"

/* The curve as PostCrvLoad sees it: its LO radius at 0x38 (LO::field_0x38, lo.h). Local until LO names the field. */
struct Curve {
    u8 unknown_0x0[0x38];
    f32 radius;
};

extern "C" {
void PostLoLoad();
f32 SRadiusCrv(Curve *);
extern f32 RO_002C0D00;

void PostCrvLoad(Curve *curve) {
    PostLoLoad();
    if (curve->radius == 1e10f) {
        curve->radius = SRadiusCrv(curve) + RO_002C0D00;
    }
}
}
