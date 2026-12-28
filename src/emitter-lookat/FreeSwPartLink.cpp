/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "slotheaps.h"
#include "sw.h"
#include "types.h"
extern SW g_sw;
extern "C" {
void FreeSwPartLink(void **ppv) {
    FreeSlotheapPv(&g_sw.field_0x3DC4, ppv);
}
}
