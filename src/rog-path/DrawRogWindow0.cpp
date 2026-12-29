/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "rogwindow.h"
extern SW g_sw;
extern "C" {

struct VIFS;
void BeginVu1ProgramA(struct VIFS *pvifs, s32 arg1, s32 arg2);
void RenderRogWindow(ROGWINDOW *pwindow, VIFS *pvifs);

void DrawRogWindow0(struct VIFS *pvifs, s32 arg1, s32 arg2) {
    RenderRogWindow(g_sw.arogwindow, pvifs);
    BeginVu1ProgramA(pvifs, arg1, arg2);
}
}
