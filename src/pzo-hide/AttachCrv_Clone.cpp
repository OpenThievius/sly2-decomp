// SPDX-License-Identifier: GPL-3.0-or-later
#include "crv.h"
#include "pzo_hide.h"

extern "C" void CloneCrv(CRV *crv, CRV *crvSrc);

extern "C" void AttachCrv_Clone(ATTACHCRV *attach, ATTACHCRV *attachSrc)
{
    BYTES8 kept = attach->kept;
    CloneCrv((CRV *)attach, (CRV *)attachSrc);
    attach->kept = kept;
}
