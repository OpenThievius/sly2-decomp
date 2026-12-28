// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "sw.h"
#include "types.h"
extern SW g_sw;
extern "C" {
void func_0020CA20(void *pv) {
    FreeSlotheapPv(&g_sw.field_0x4660, pv);
}
}
