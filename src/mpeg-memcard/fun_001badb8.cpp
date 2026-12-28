/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "dl.h"
extern SW g_sw;
extern "C" void AppendDlEntry(DL *pdl, void *pv);
extern "C" {

void func_001F3EA8(SO *self);

void func_001BADB8(SO *pentry) {
    func_001F3EA8(pentry);
    AppendDlEntry(&g_sw.field_0x3FC0, pentry);
}
}
