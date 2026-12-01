// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
extern "C" DCB *PdcbAllocSw(SW *psw)
{
    s32 idcb = psw->cdcb;
    psw->cdcb = idcb + 1;
    return psw->adcb + idcb;
}
