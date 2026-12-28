// SPDX-License-Identifier: GPL-3.0-or-later
#include "pzo_hide.h"

extern "C" void CloneXfm(void *, void *);

extern "C" void AttachCyl_Clone(ATTACHCYL *attach, ATTACHCYL *attachSrc)
{
    BYTES8 kept = attach->kept;
    CloneXfm(attach, attachSrc);
    attach->kept = kept;
}
