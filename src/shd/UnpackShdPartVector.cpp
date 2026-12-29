// SPDX-License-Identifier: GPL-3.0-or-later
#include "shd.h"
#include "types.h"
#include "vifs.h"
extern "C" {
/* unpacks the fourth quadword of one of the shader's parts */
s32 UnpackShdPartVector(SHD *pshd, s32 ipart, s32 iqw, VIFS *pvifs) {
    QW qwPart __attribute__((aligned(16)));
    SHDPART *ppart = &pshd->apart[ipart];
    qwPart = ((QW *)ppart->memory)[3];
    pvifs->AddVifUnpack(UPK_V4_32, 1, &qwPart, iqw);
    return 1;
}

}
