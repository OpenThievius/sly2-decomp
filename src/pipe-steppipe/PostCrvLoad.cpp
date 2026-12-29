// SPDX-License-Identifier: GPL-3.0-or-later
#include "crv.h"

extern "C" void PostLoLoad(LO *plo);
extern "C" {
extern f32 RO_002C0D00;

void PostCrvLoad(CRV *crv) {
    PostLoLoad(crv);
    if (crv->radius == 1e10f) {
        crv->radius = SRadiusCrv(crv) + RO_002C0D00;
    }
}
}
