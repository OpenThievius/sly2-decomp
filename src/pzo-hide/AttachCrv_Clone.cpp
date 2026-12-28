// SPDX-License-Identifier: GPL-3.0-or-later
#include "pzo_hide.h"

extern "C" void CloneCrv(void *, void *);

extern "C" void AttachCrv_Clone(ATTACHCRV *attach, ATTACHCRV *attachSrc)
{
    BYTES8 kept = attach->kept;
    CloneCrv(attach, attachSrc);
    attach->kept = kept;
}
