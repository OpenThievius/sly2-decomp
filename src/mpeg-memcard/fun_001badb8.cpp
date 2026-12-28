/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "dl.h"
extern SW B_003DD490;
extern "C" void AppendDlEntry(DL *pdl, void *pv);
extern "C" {

void func_001F3EA8();

void func_001BADB8(void *pentry) {
    func_001F3EA8();
    AppendDlEntry(&B_003DD490.field_0x3FC0, pentry);
}
}
