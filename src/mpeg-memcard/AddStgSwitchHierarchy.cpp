/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "dl.h"
extern SW g_sw;
extern "C" void AppendDlEntry(DL *pdl, void *pv);
extern "C" {

void AddSoHierarchy(SO *self);

void AddStgSwitchHierarchy(SO *pentry) {
    AddSoHierarchy(pentry);
    AppendDlEntry(&g_sw.field_0x3FC0, pentry);
}
}
