// SPDX-License-Identifier: GPL-3.0-or-later
#include "ee.h"
#include "ps2inline.h"

/* Waits until every path to the GS is idle: the VIF1 and GIF DMA channels stopped, VIF1 idle, VU1 not running and no GIF path active.
   Returns 0 */
extern "C" int sceGsSyncPath(int arg0, int arg1)
{
    int busy;
    do {
        busy = 0;
        if (EE_REGISTER(volatile u32, 0x10009000) & 0x100)
            busy = 1;
        if (EE_REGISTER(volatile u32, 0x1000A000) & 0x100)
            busy |= 2;
        if (EE_REGISTER(volatile u32, 0x10003C00) & 3)
            busy |= 4;
        if (ReadVpuStatusRegister() & 0x100)
            busy |= 8;
        if (EE_REGISTER(volatile u32, 0x10003020) & 0xC00)
            busy |= 0x10;
    } while (busy != 0);
    return 0;
}
