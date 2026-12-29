// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "types.h"
#include "slotheaps.h"
extern SW g_sw;
extern "C" {

struct SLOTHEAP;

/* the callers pass the block size (0x40, 0xD0); the slot heap ignores it, as a class operator new does */
void *PvAllocJumpAnim(u32 cb) {
    return PvAllocSlotheapImpl(&g_sw.field_0x4648);
}
}
