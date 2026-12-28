/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "types.h"
#include "slotheaps.h"
extern SW g_sw;
extern "C" {

struct SLOTHEAP;

struct PARTLINK *PvAllocSwPartLink(int cb) {
    return (struct PARTLINK *)PvAllocSlotheapImpl(&g_sw.field_0x3DC4);
}
}
