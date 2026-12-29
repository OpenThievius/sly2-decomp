// SPDX-License-Identifier: GPL-3.0-or-later
#include "shd.h"
#include "types.h"
#include "vifs.h"

extern "C" {
/* unpacks one of the shader's parts to VU memory and returns its quadword count */
s32 CqwUnpackShdPart(SHD *pshd, s32 ipart, s32 iqw, VIFS *pvifs) {
    SHDPART *ppart = &pshd->apart[ipart];
    pvifs->AddVifUnpack(UPK_V4_32, ppart->count, ppart->memory, iqw);
    return ppart->count;
}

}
