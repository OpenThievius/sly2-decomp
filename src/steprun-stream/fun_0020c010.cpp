// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "types.h"
extern SW B_003DD490;
extern "C" {

struct SLOTHEAP;
void *PvAllocSlotheapImpl(struct SLOTHEAP *pslotheap);

/* the callers pass the block size (0x40, 0xD0); the slot heap ignores it, as a class operator new does */
void *func_0020C010(u32 cb) {
    return PvAllocSlotheapImpl(&B_003DD490.field_0x4648);
}
}
