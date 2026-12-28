// SPDX-License-Identifier: GPL-3.0-or-later
#include "crv.h"
struct XFM;
extern "C" void InitXfm(XFM *pxfm);
extern "C" void InitCrv(CRV *crv)
{
    InitXfm((XFM *)crv);
    crv->field_0x148 = -1;
    crv->icvHint = 1;
}
