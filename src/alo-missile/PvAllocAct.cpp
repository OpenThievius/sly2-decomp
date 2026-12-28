/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "slotheaps.h"
extern SW B_003DD490;
extern "C" {
struct SLOTHEAP;


void *PvAllocAct(int cb) {
    return PvAllocSlotheapImpl(&B_003DD490.slotheapAct);
}
}
