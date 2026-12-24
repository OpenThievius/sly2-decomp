/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "types.h"
extern SW B_003DD490;
extern "C" {

struct SLOTHEAP;
char *PvAllocSlotheapImpl(struct SLOTHEAP *pslotheap);

struct PARTLINK *func_0012CE50(int cb) {
    return (struct PARTLINK *)PvAllocSlotheapImpl(&B_003DD490.field_0x3DC4);
}
}
