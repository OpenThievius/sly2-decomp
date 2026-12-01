// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
extern "C" void func_001A3078(void **pslot);
extern "C" void *B_002E1E60;
extern "C" void IncrementSwShowCount(SW *psw)
{
    s32 cshow = psw->cshow + 1;
    psw->cshow = cshow;
    if (cshow == 1) {
        func_001A3078(&B_002E1E60);
    }
}
