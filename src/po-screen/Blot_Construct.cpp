// SPDX-License-Identifier: GPL-3.0-or-later
#include "blot.h"

extern "C" {
void InitSl(SL *, s32);
extern char g_vtableBlot;

BLOTVIEW *Blot_Construct(BLOTVIEW *blot) {
    blot->vtable = &g_vtableBlot;
    blot->cur = -1;
    unsigned ilabel = 0;
    blot->field_0x0 = 0;
    blot->field_0x4 = 0;
    for (; ilabel < 10; ilabel++)
        blot->alabel[ilabel] = -1;
    InitSl(&blot->sl, 0x68);
    return blot;
}
}
