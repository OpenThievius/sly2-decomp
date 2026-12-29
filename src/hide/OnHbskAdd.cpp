/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "hbsk.h"
extern SW g_sw;
extern "C" void AppendDlEntry(DL *pdl, void *pv);
extern "C" {

struct SO;
void AddSoHierarchy(SO *self);

void OnHbskAdd(struct HBSK *phbsk) {
    AddSoHierarchy(phbsk);
    AppendDlEntry(&g_sw.dlHbsk, phbsk);
}
}
