/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "dl.h"
extern SW g_sw;
extern "C" void RemoveDlEntry(DL *pdl, void *pv);
extern "C" {

void RemoveSoHierarchy(SO *palo);

void RemoveStgSwitchHierarchy(SO *pentry) {
    RemoveSoHierarchy(pentry);
    RemoveDlEntry(&g_sw.field_0x3FC0, pentry);
}
}
