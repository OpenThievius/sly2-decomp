// SPDX-License-Identifier: GPL-3.0-or-later
#include "spire.h"
#define FLT_MAX 3.402823466e+38f
extern "C" void InitXfm_thunk(SPIRE *);
void InitSpire(SPIRE *pspire)
{
    InitXfm_thunk(pspire);
    pspire->dzMax = FLT_MAX;
}
