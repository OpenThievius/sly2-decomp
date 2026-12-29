/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "types.h"
#include "dl.h"
#include "guard.h"
extern SW g_sw;
extern "C" void AppendDlEntry(DL *pdl, void *pv);
extern "C" {


struct ALERT *InitAlert(struct ALERT *palert, struct LO *palo) {
    palert->palo = palo;
    palert->field_0x14 = 1.0f;
    palert->radCone = 2.0f;
    palert->field_0x10 = -1;
    palert->field_0x8 = -1;
    AppendDlEntry(&g_sw.dlAlert, palert);
    return palert;
}
}
