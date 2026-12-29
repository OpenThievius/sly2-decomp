/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "ps2inline.h"
#include "interrupts.h"
extern s32 func_00234770(s32);
s32 DisableIntcSafe(s32 argument)
{
    s32 result;
    u32 enabled = ReadStatusRegister();
    enabled &= 0x10000;
    if (enabled)
        DIntr();
    result = func_00234770(argument);
    MemoryBarrier();
    if (enabled)
        EIntr();
    return result;
}
