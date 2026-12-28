/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "dl.h"
extern SW g_sw;
extern "C" void RemoveDlEntry(DL *pdl, void *pv);
extern "C" {

void func_001F3E00();

void func_001BAD80(void *pentry) {
    func_001F3E00();
    RemoveDlEntry(&g_sw.field_0x3FC0, pentry);
}
}
