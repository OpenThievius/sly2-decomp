/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
u64 SecondsToTimerTicks(u32 seconds, u32 microseconds)
{
    return (u64)seconds * 0x8CA0000 + (u64)microseconds * 0x8CA0000 / 1000000;
}
