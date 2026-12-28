// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
struct OPTSET;
extern "C" OPTSET *PoptsetAllocSw(SW *psw)
{
    s32 ioptset = psw->coptset;
    psw->coptset = ioptset + 1;
    return psw->aoptset + ioptset;
}
