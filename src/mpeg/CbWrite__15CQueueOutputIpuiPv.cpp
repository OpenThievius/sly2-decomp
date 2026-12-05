/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "ps2inline.h"

s32 CbWrite__15CQueueOutputIpuiPv(void *self, u32 size, u32 address)
{
    s32 count;

    count = size & 0xFFFFFFF0;
    if (count > 0x1000) {
        count = 0x1000;
    }
    *(volatile u32 *)0x1000B420 = (u32)count >> 4;
    *(volatile u32 *)0x1000B410 = address & 0x0FFFFFFF;
    *(volatile u32 *)0x1000B400 = 0x101;
    MemoryBarrier();
    return count;
}
