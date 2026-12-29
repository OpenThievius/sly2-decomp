// SPDX-License-Identifier: GPL-3.0-or-later
#include "crv.h"

extern "C" void PostLoLoad(LO *plo);
extern "C" {
extern f32 RO_002C1EC0;

void Pipe_PostLoLoad(CRV *pcrv) {
    PostLoLoad(pcrv);
    if (pcrv->radius == 1e10f) {
        pcrv->radius = SRadiusCrv(pcrv) + RO_002C1EC0;
    }
}
}
