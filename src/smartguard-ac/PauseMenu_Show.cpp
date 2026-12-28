// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "clock.h"
struct JOBMGR;
extern "C" {
void CGc_PushScreen();
void SetClockRate(CLOCK *clocks, int index, float rate);
void SetHandsOff(SW *psw, int index);
extern "C" void bevy_camera_follow_activity(JOBMGR *mgr, int event, void *arg);
extern JOBMGR g_jobmgr;
extern SW g_sw;

void PauseMenu_Show(void) {
    CGc_PushScreen();
    SetClockRate(&g_2dded0, 0, 0.0f);
    SetHandsOff(&g_sw, 0);
    bevy_camera_follow_activity(&g_jobmgr, 0x28, 0);
}
}
