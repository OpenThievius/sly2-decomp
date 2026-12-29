/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "hbsk.h"
extern SW g_sw;
extern "C" void RemoveDlEntry(DL *pdl, void *pv);
extern "C" {

struct SO;
void RemoveSoHierarchy(SO *palo);

void OnHbskRemove(struct HBSK *phbsk) {
    RemoveSoHierarchy(phbsk);
    RemoveDlEntry(&g_sw.dlHbsk, phbsk);
}
}
