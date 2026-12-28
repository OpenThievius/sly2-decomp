// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "clock.h"
#include "pausemenu.h"
extern "C" {
void CGc_PopScreen();
void ClearHandsOff(SW *psw, int index);
void SetClockRate(float *clocks, int index, float rate);
extern "C" void bevy_camera_follow_activity(void *pmgr, int event, void *parg);
extern char g_jobmgr;
extern SW g_sw;

void PauseMenu_Hide(PAUSEMENU *pmenu) {
    CGc_PopScreen();
    pmenu->depth = 0;
    SetClockRate(&g_2dded0.t, 0, 1.0f);
    ClearHandsOff(&g_sw, 0);
    bevy_camera_follow_activity(&g_jobmgr, 0x2C, 0);
}
}
