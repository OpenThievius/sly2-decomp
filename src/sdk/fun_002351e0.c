/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "ps2inline.h"
extern s32 func_00239450(void);
extern void func_002394A0(void);
extern s32 func_00234790(s32);
s32 func_002351E0(s32 argument)
{
    s32 result;
    u32 enabled = ReadStatusRegister();
    enabled &= 0x10000;
    if (enabled)
        func_00239450();
    result = func_00234790(argument);
    MemoryBarrier();
    if (enabled)
        func_002394A0();
    return result;
}
