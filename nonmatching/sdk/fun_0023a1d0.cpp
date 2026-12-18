// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
extern "C" {
extern volatile u64 D_002C5A30; // volatile-ok: the alarm interrupt advances the timer epoch
u64 func_0023A1D0(void)
{
    volatile u32 *timer = (volatile u32 *)0x10001000;
    u64 count = timer[0];
    s32 mode = timer[4];
    u64 ticks = D_002C5A30;
    if (mode & 0x800) {
        count = timer[0];
        ticks++;
    }
    mode &= 3;
    u32 shift = mode == 0 ? 0 : 2;
    return ((ticks << 16) | count) << (shift << mode);
}
}
