// SPDX-License-Identifier: GPL-3.0-or-later
#include "crv.h"
float GModPositive(float value, float modulus);
extern "C" {


f32 UWrapCrv(CRV *crv, f32 u) {
    if (crv->closed != 0) {
        f32 uMin = crv->au[0];
        f32 uMax = crv->au[crv->ccv - 1];
        if (uMin <= u && u <= uMax)
            return u;
        u = uMin + GModPositive(u - uMin, uMax - uMin);
    }
    return u;
}
}
