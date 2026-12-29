// SPDX-License-Identifier: GPL-3.0-or-later
#include "crv.h"
#include "ropesim.h"
extern "C" {
ROPESIM *PattachCrv(CRV *pcrv, s32 n);

f32 SEndCrvAttachment(CRV *pcrv) {
    return pcrv->ccv > 0 ? PattachCrv(pcrv, 0)->as[pcrv->ccv - 1] : 0.0f;
}

}
