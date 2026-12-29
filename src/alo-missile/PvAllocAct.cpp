/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "slotheaps.h"
extern SW g_sw;
extern "C" {
struct SLOTHEAP;


void *PvAllocAct(int cb) {
    return PvAllocSlotheapImpl(&g_sw.slotheapAct);
}
}
