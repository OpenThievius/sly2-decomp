// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "crv.h"
#include "dl.h"

extern SW g_sw;

extern "C" void AppendDlEntry(DL *pdl, void *pv);
extern "C" {
struct LO;
void AddLoGrfEntry(LO *plo);

void AddCrv(struct CRV *crv) {
    AddLoGrfEntry(crv);
    AppendDlEntry(&g_sw.dlCrv, crv);
}
}
