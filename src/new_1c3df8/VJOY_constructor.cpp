// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "joy.h"
extern SW g_sw;
extern "C" {
void AppendSlEntry(void *, JOY *);
extern char D_002CA240;

JOY *VJOY_constructor(JOY *pjoy, s32 ppo) {
    pjoy->field_0x0 = 0;
    pjoy->field_0x4 = 0;
    pjoy->pvtbl = &D_002CA240;
    ResetVjoy(pjoy);
    pjoy->vjoym = -1;
    pjoy->field_0x7C = ppo;
    AppendSlEntry(&g_sw.pvjoyFirst, pjoy);
    return pjoy;
}
}
