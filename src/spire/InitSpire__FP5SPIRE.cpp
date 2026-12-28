// SPDX-License-Identifier: GPL-3.0-or-later
#include "spire.h"
struct XFM;
#define FLT_MAX 3.402823466e+38f
extern "C" void InitXfm_thunk(struct XFM *pxfm);
void InitSpire(SPIRE *pspire)
{
    InitXfm_thunk((XFM *)pspire);
    pspire->dzMax = FLT_MAX;
}
