/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "ee.h"
#include "ps2inline.h"

s32 HandleMpegDma4(void *unusedArgument, u32 *transfer)
{
    u32 maximumQuadwords;

    maximumQuadwords = 0xFFFF;
    *(volatile u32 *)0x1000E010 = 0x10;
    if (transfer[0] == 0) {
        MemoryBarrier();
        EnableInterrupts();
        return 1;
    }
    if (transfer[0] > maximumQuadwords) {
        *(volatile u32 *)0x1000B410 = transfer[1];
        *(volatile u32 *)0x1000B420 = maximumQuadwords;
        *(volatile u32 *)0x1000B400 = 0x101;
        transfer[1] = EE_PHYSICAL(transfer[1] + (maximumQuadwords << 4));
        transfer[0] -= maximumQuadwords;
    } else {
        *(volatile u32 *)0x1000B410 = transfer[1];
        *(volatile u32 *)0x1000B420 = transfer[0];
        *(volatile u32 *)0x1000B400 = 0x101;
        transfer[0] = 0;
    }
    MemoryBarrier();
    EnableInterrupts();
    return 0;
}
