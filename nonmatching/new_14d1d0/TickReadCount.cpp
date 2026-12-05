// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ps2inline.h"
#include "clock.h"

extern "C" s64 TickReadCount(CLOCK *clock)
{
    u64 count = ReadCountRegister();
    count = count & 0xFFFFFFFFUL;
    if (count < clock->tickLast)
        clock->tickWraps = clock->tickWraps + 1;
    clock->tickLast = count;
    return ((s64)clock->tickWraps << 32) | count;
}
