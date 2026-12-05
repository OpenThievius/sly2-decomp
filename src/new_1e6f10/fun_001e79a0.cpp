// SPDX-License-Identifier: GPL-3.0-or-later
#include "crv.h"
#include "ropesim.h"
extern "C" {
ROPESIM *PattachCrv(CRV *pcrv, s32 n);

f32 func_001E79A0(CRV *pcrv) {
    f32 result;
    if (pcrv->ccv > 0) {
        { result = PattachCrv(pcrv, 0)->as[pcrv->ccv - 1]; goto done; }
    }
    { result = 0.0f; goto done; }
done:
    return result;
}

}
