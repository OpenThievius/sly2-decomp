// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ps2inline.h"

extern "C" int iSignalSema(int);

extern "C" s32 func_00235758(int, int, int, int semaphoreId)
{
    iSignalSema(semaphoreId);
    MemoryBarrier();
    EnableInterrupts();
    return 0;
}
