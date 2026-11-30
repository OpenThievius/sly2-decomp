/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "ps2inline.h"
typedef struct {
    u64 test1;
    u64 test1Address;
    u64 prim;
    u64 primAddress;
    u64 rgbaq;
    u64 rgbaqAddress;
    u64 xyz2Upper;
    u64 xyz2UpperAddress;
    u64 xyz2Lower;
    u64 xyz2LowerAddress;
    u64 test2;
    u64 test2Address;
} ClearEnv;

int sceGsSetDefClear(ClearEnv *env, short ztest, short x, short y, short width, short height, int red, int green, u8 blue, u8 alpha, u32 depth)
{
    u64 depthBits = (u64)depth << 32;
    env->test1Address = 0x47;
    env->test1 = 0x30000;
    env->primAddress = 0;
    env->prim = 6;
    env->rgbaqAddress = 1;
    env->rgbaq = ((u64)(red & 0xFF) | 0x3F80000000000000UL) | (u64)blue << 16 | (u64)(green & 0xFF) << 8 | (u64)alpha << 24;
    env->xyz2UpperAddress = 5;
    env->xyz2Upper = (u64)(x << 4) | (u64)(y << 4) << 16 | depthBits;
    env->xyz2LowerAddress = 5;
    env->xyz2Lower = (u64)((x + width) << 4) | (u64)((y + height) << 4) << 16 | depthBits;
    env->test2Address = 0x47;
    if (ztest != 0) {
        env->test2 = (u64)(ztest & 3) << 17 | 0x10000;
    } else {
        env->test2 = 0x30000;
    }
    MemoryBarrier();
    return 6;
}
