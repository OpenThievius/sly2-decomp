// SPDX-License-Identifier: GPL-3.0-or-later
#include "pzo_hide.h"

extern "C" void CloneXfm(void *, void *);

extern "C" void AttachFlat_Clone(ATTACHFLAT *attach, ATTACHFLAT *attachSrc)
{
    BYTES8 kept = attach->kept;
    CloneXfm(attach, attachSrc);
    attach->kept = kept;
}
