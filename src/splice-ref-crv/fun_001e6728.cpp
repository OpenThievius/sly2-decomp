// SPDX-License-Identifier: GPL-3.0-or-later
#include "crv.h"
extern "C" float SWrapCrv(CRV *, float);
extern "C" f32 SMinCrv(struct CRV *crv);
extern "C" f32 SMaxCrv(struct CRV *crv);
extern "C" float func_001E6728(CRV *pcrv, float s)
{
    if (pcrv->closed != 0)
        return SWrapCrv(pcrv, s);
    float sMin = SMinCrv(pcrv);
    float sMax = SMaxCrv(pcrv);
    float sClamped;
    if (s < sMin)
        sClamped = sMin;
    else if (sMax < s)
        sClamped = sMax;
    else
        sClamped = s;
    return sClamped;
}
