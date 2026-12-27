// SPDX-License-Identifier: GPL-3.0-or-later
#include "crv.h"
extern "C" float GModPositive__Fff(float, float);
extern "C" float SWrapCrv(CRV *crv, float s)
{
    if (crv->closed == 0)
        return s;
    float sMax = crv->as[crv->ccv - 1];
    if (s >= 0.0f && s <= sMax)
        return s;
    return GModPositive__Fff(s, sMax);
}
