// SPDX-License-Identifier: GPL-3.0-or-later
#include "crv.h"

extern "C" {
void PostLoLoad();
f32 SRadiusCrv(CRV *);
extern f32 RO_002C0D00;

void PostCrvLoad(CRV *crv) {
    PostLoLoad();
    if (crv->radius == 1e10f) {
        crv->radius = SRadiusCrv(crv) + RO_002C0D00;
    }
}
}
