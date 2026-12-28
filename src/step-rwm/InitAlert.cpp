/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "types.h"
#include "dl.h"
#include "guard.h"
extern SW B_003DD490;
extern "C" void AppendDlEntry(DL *pdl, void *pv);
extern "C" {


struct ALERT *InitAlert(struct ALERT *palert, struct LO *palo) {
    palert->palo = palo;
    palert->field_0x14 = 1.0f;
    palert->radCone = 2.0f;
    palert->field_0x10 = -1;
    palert->field_0x8 = -1;
    AppendDlEntry(&B_003DD490.dlAlert, palert);
    return palert;
}
}
